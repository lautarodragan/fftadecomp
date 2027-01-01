"""Compile the selected modules to relocatable objects, and read symbol bindings.

Shared by the movable-code build. The compile commands are those of
tools/build_rom.py; the only difference is that the object is kept instead of
being linked alone at its original address.
"""
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import tempfile
import threading

import build_rom

ROOT = Path(__file__).resolve().parents[1]
CACHE_SCHEMA = b"shiftable-object-v1"


def sha(data):
    return hashlib.sha256(data).hexdigest()


def relative(path):
    """Relative to the tree when inside it, so that a copy of the tree (a mod)
    shares the cache and is checked against its own files."""
    path = Path(path)
    return str(path.relative_to(ROOT) if path.is_relative_to(ROOT) else path)


def load_config():
    config = json.loads((ROOT / "config/completed-build.json").read_text())
    config["modules"].sort(key=lambda m: m["offset"])
    return config


class ObjectBuilder:
    """Content-addressed object cache: key = preprocessed source + tools + flags."""

    def __init__(self, cache):
        self.cache = Path(cache)
        self.cache.mkdir(parents=True, exist_ok=True)
        self.assembler = shutil.which("arm-none-eabi-as")
        if self.assembler is None:
            raise SystemExit("Install binutils-arm-none-eabi before building")
        tools = [Path(self.assembler).resolve().read_bytes()]
        self.compilers = {}
        for name, relative in build_rom.MODULE_COMPILERS.items():
            path = build_rom.BUILD_ROOT / relative
            if path.is_file():
                self.compilers[name] = sha(path.read_bytes())
        includes = b"".join(p.read_bytes() for p in sorted((ROOT / "include").rglob("*.inc")))
        self.file_hashes = {}
        self.common = CACHE_SCHEMA + sha(tools[0]).encode() + sha(includes).encode()
        self.hits = self.misses = 0

    def build(self, module):
        """Return the object bytes or raise. Never reads the ROM.

        Each module remembers the files its last compilation read. While none of
        them changed, the stored object is used without running the preprocessor."""
        source = ROOT / module["source"]
        profile = module.get("compiler", "agbcc") if module["kind"] != "assembly" else "assembly"
        note = self.cache / (sha(b"\0".join([
            self.common, self.compilers.get(profile, profile).encode(),
            json.dumps([module["source"], module.get("compiler_flags"),
                        module.get("compiler_data_policy")], sort_keys=True).encode()])) + ".inputs")
        if note.is_file():
            row = json.loads(note.read_text())
            entry = self.cache / (row["object"] + ".o")
            if entry.is_file() and all(self.file_hash(p) == h for p, h in row["inputs"]):
                self.hits += 1
                return entry.read_bytes()
        key, data, inputs = self._build(module, source)
        text = json.dumps({"object": key, "inputs": [[p, self.file_hash(p)] for p in map(relative, inputs)]})
        temporary = note.with_suffix(f".{os.getpid()}.{threading.get_ident()}")
        temporary.write_text(text)
        os.replace(temporary, note)
        return data

    def file_hash(self, path):
        if path not in self.file_hashes:
            p = ROOT / path
            self.file_hashes[path] = sha(p.read_bytes()) if p.is_file() else None
        return self.file_hashes[path]

    def _build(self, module, source):
        with tempfile.TemporaryDirectory(prefix="obj-", dir=self.cache) as tmp:
            tmp = Path(tmp)
            flags = module.get("compiler_flags", ["-O0", "-mthumb-interwork"])
            policy = module.get("compiler_data_policy")
            inputs = [source]
            if module["kind"] == "assembly":
                build_rom.validate_original_assembly(module, source)
                text, tool = source.read_bytes(), "assembly"
            else:
                build_rom.run([*build_rom.c_preprocessor_command(module, source),
                               "-MD", "-MF", str(tmp / "m.d"), "-o", str(tmp / "m.i")])
                rule = (tmp / "m.d").read_text().replace("\\\n", " ").split(":", 1)[1]
                inputs = [Path(p).resolve() for p in rule.split()]
                profile = module.get("compiler", "agbcc")
                if profile not in self.compilers:
                    raise SystemExit("Compiler missing; run python3 tools/bootstrap.py first")
                text, tool = (tmp / "m.i").read_bytes(), self.compilers[profile]
            key = sha(b"\0".join([self.common, tool.encode(), json.dumps(flags).encode(),
                                  json.dumps(policy, sort_keys=True).encode(), text]))
            entry = self.cache / (key + ".o")
            if entry.is_file():
                self.hits += 1
                return key, entry.read_bytes(), inputs
            self.misses += 1
            assembly = source
            if module["kind"] != "assembly":
                assembly = tmp / "m.s"
                build_rom.run([str(build_rom.module_compiler(module)),
                               *[f for f in flags if not f.startswith(("-D", "-U"))],
                               str(tmp / "m.i"), "-o", str(assembly)])
                if policy is not None:
                    try:
                        normalized, _ = build_rom.normalize_compiler_switch_literal(
                            assembly.read_text(), policy)
                        assembly.write_text(normalized)
                    except ValueError:
                        # The policy pins the retail compiler output. An edited source
                        # no longer matches it: keep its .rodata, which is linked too.
                        pass
            include = ["-I", str(ROOT / "include")] if module["kind"] == "assembly" else []
            build_rom.run([self.assembler, "-mcpu=arm7tdmi", "-mthumb-interwork", *include,
                           str(assembly), "-o", str(tmp / "m.o")])
            os.replace(tmp / "m.o", entry)
            return key, entry.read_bytes(), inputs

    def build_all(self, modules, jobs):
        with ThreadPoolExecutor(max_workers=jobs) as pool:
            return dict(zip((m["name"] for m in modules), pool.map(self.build, modules)))


BINDING = re.compile(r"^\s*\.(thumb_set|set|equ)\s+([A-Za-z_]\w*)\s*,\s*(0x[0-9a-fA-F]+|\d+)\s*$", re.M)
SCRIPT_BINDING = re.compile(r"^\s*([A-Za-z_]\w*)\s*=\s*(0x[0-9a-fA-F]+)\s*;\s*$", re.M)


def parse_bindings(text):
    """{name: (value, is_thumb)} from an interface file. Names must be unique."""
    result = {}
    for kind, name, value in BINDING.findall(text):
        row = (int(value, 0), kind == "thumb_set")
        if result.setdefault(name, row) != row:
            raise ValueError("conflicting binding of " + name)
    return result


class Bindings:
    """Resolve an external name as the one-module link does."""

    def __init__(self):
        self.script = {n: (int(v, 0), False) for n, v in SCRIPT_BINDING.findall(
            (ROOT / "config/symbols.ld").read_text())}
        self.shared = parse_bindings((ROOT / "asm/external_thumb_symbols.s").read_text())
        self.local = {}

    def supplement(self, module):
        path = build_rom.external_symbol_supplement(module)
        if path is None:
            return {}
        if path not in self.local:
            self.local[path] = parse_bindings(path.read_text())
        return self.local[path]

    def lookup(self, module, name):
        """(value, is_thumb), or None when nothing binds this name."""
        if name in self.script:            # linker-script assignments win
            return self.script[name]
        row = self.supplement(module).get(name)
        if row is None and module.get("external_symbols", True) \
                and name not in module.get("external_exclude_symbols", []):
            row = self.shared.get(name)
        return row
