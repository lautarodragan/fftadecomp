#!/usr/bin/env python3
"""Give functions, data, struct fields and source files their real names.

  python3 tools/names.py find 0x0802DA00        what is at an address, or what a name was
  python3 tools/names.py todo 0802D700 08030200 functions of a range without a reviewed name
  python3 tools/names.py check                  validate config/names/*.csv
  python3 tools/names.py apply [--dry-run]      bring the tree in line with the lists
  python3 tools/names.py verify --input ROM --work DIR [--exact]

The lists in config/names/ are the source of truth, not a diff: "apply" can be run
again at any time, for example after a rebase, and changes only what is not in line
yet. It compiles every affected module before it writes anything, and refuses when
the generated code would differ. See docs/naming.md.
"""
import argparse
from collections import Counter, defaultdict
import csv
import hashlib
import io
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

import build_rom
import elf32
import rename_plan
from rename_plan import Plan, RenameError, Source, Tree, WORD
import shiftable_objects as objects

ROOT = Path(__file__).resolve().parents[1]
LISTS = "config/names"
COLUMNS = ["kind", "address", "name", "old", "file", "confidence", "evidence"]
KINDS = {"function": r"[A-Z][A-Za-z0-9]*(_[A-Za-z0-9]+)*",
         "data": r"g[A-Z][A-Za-z0-9]*(_[A-Za-z0-9]+)*",
         "local": r"[A-Za-z_]\w*"}
LIBRARY = r"[A-Za-z_]\w*"                     # evidence begins with "Public name"
CONFIDENCE = ("sure", "likely", "guess")
STAGED = ("src", "include", "asm", "config", "tools")
# Prose that describes the current tree. Dated reports and provenance stay as written.
PROSE = ("README.md", "CONTRIBUTING.md", "docs", ".agents", "src", "undone")
NOT_PROSE = re.compile(r"^(docs/(naming|upstream-.*|campaigns/.*|fork-plan)|docs/naming/.*)\.md$|\.json$")


def sha(data):
    return hashlib.sha256(data).hexdigest()


# --- the lists -------------------------------------------------------------

def read_lists(root=ROOT):
    rows = []
    for path in sorted((Path(root) / LISTS).glob("*.csv")):
        with path.open(newline="") as f:
            reader = csv.DictReader(f)
            if reader.fieldnames != COLUMNS:
                raise RenameError(f"{path.name}: the columns must be {','.join(COLUMNS)}")
            for number, row in enumerate(reader, 2):
                if None in row or None in row.values():
                    raise RenameError(f"{path.name}:{number}: wrong number of fields")
                rows.append({**row, "where": f"{path.name}:{number}", "list": path.name})
    return rows


def write_list(path, rows):
    out = io.StringIO()
    writer = csv.DictWriter(out, COLUMNS, lineterminator="\n", extrasaction="ignore")
    writer.writeheader()
    writer.writerows(rows)
    path.write_text(out.getvalue())


def check_rows(rows, tree):
    """Everything that can be refused without looking inside the sources."""
    bad, seen, files = [], {}, {}
    for r in rows:
        def no(why):
            bad.append(f"{r['where']}: {r['name']}: {why}")
        if r["kind"] not in KINDS:
            no("kind must be " + ", ".join(KINDS))
            continue
        form = LIBRARY if r["evidence"].startswith("Public name") else KINDS[r["kind"]]
        if not re.fullmatch(form, r["name"]):
            no(f"not a valid {r['kind']} name (docs/naming.md)")
        if r["confidence"] not in CONFIDENCE:
            no("confidence must be " + ", ".join(CONFIDENCE))
        if (r["confidence"] == "guess") != r["name"].lower().endswith("_maybe"):
            no("a guess, and only a guess, ends in _Maybe (functions, data) or _maybe")
        if not r["evidence"].strip():
            no("evidence is missing")
        if r["kind"] == "local":
            if not r["old"] or " " in r["old"]:
                no("a local row needs the one old name")
            if bool(r["address"]) == bool(r["file"]):
                no("a local row needs either module addresses or a header file")
            if r["file"] and not tree.exists(r["file"]):
                no(f"{r['file']} does not exist")
            for a in r["address"].split():
                if int(a, 16) not in tree.owner:
                    no(f"{a} is not a function")
            continue
        if not re.fullmatch(r"0x[0-9A-F]{8}", r["address"]):
            no("write the address as 0x0802DA00")
            continue
        address = int(r["address"], 16)
        if (r["kind"] == "function") != (address in tree.owner):
            no("not a function entry" if r["kind"] == "function" else "this is a function entry")
        for key, table in (("address", seen), ("name", seen)):
            if r[key] in table:
                no(f"{r[key]} is also in {table[r[key]]}")
            table[r[key]] = r["where"]
        if r["file"]:
            if r["kind"] != "function" or not re.fullmatch(r"src/([a-z0-9-]+/)+[a-z0-9_]+\.[cs]", r["file"]):
                no("file must be src/<area>/<lower_case>.c, for a function")
            elif address in tree.owner:
                old = tree.owner[address][0]["source"]
                if files.setdefault(r["file"], old) != old:
                    no(f"{r['file']} is the target of two sources")
                if r["file"] != old and tree.exists(r["file"]):
                    no(f"{r['file']} already exists and holds something else")
    if bad:
        raise RenameError("the lists have errors:\n  " + "\n  ".join(bad))


# --- compile before and after ----------------------------------------------

def signature(raw, lookup):
    """The bytes that linking will give, and the calls, without any name in them."""
    elf = elf32.read(raw)
    rows = []
    for index, section in enumerate(elf.sections):
        if not section.flags & elf32.SHF_ALLOC or not section.size:
            continue
        data = bytearray(section.data)
        for where, kind, number in elf.relocations(index):
            s = elf.symbols[number]
            if s.shndx == elf32.SHN_UNDEF:
                bound = lookup(s.name)
                target = bound[0] | bound[1] if bound else s.name
            else:
                target = (s.shndx, s.value)
            if kind == elf32.R_ARM_THM_CALL and isinstance(target, int):
                target &= ~1                   # a call needs no Thumb bit
            if kind == elf32.R_ARM_ABS32 and isinstance(target, int):
                word = int.from_bytes(data[where:where + 4], "little") + target
                data[where:where + 4] = (word & 0xFFFFFFFF).to_bytes(4, "little")
            else:
                rows.append((where, kind, target))
        rows.append((section.name, bytes(data)))
    text = elf.section_index(".text")
    rows.append(sorted((s.value, s.type) for s in elf.symbols
                       if s.bind == elf32.STB_GLOBAL and s.shndx == text))
    return rows


class Compiler:
    def __init__(self, root, jobs):
        self.root, self.jobs = Path(root), jobs

    def signatures(self, modules):
        """{module name: signature, or the compiler's messages when it fails}"""
        objects.ROOT = build_rom.ROOT = self.root
        try:
            builder = objects.ObjectBuilder(build_rom.BUILD_ROOT / "shiftable/objects")
            bindings = objects.Bindings()

            def one(m):
                try:
                    return signature(builder.build(m), lambda n: bindings.lookup(m, n))
                except subprocess.CalledProcessError as error:
                    return (error.stderr or str(error)).strip()
            with objects.ThreadPoolExecutor(self.jobs) as pool:
                return dict(zip((m["name"] for m in modules), pool.map(one, modules)))
        finally:
            objects.ROOT = build_rom.ROOT = ROOT


def renamed_policy(root, tree, module, row, names):
    """compiler_data_policy pins the compiler's output by its hash, names included."""
    policy = json.loads(json.dumps(row["compiler_data_policy"]))
    for o in policy["objects"]:
        target, plus, offset = o["target"].partition("+")
        address = tree.lookup(module, target)
        if isinstance(address, int) and address in names:
            o["target"] = names[address] + plus + offset
    build_rom.ROOT = root
    try:
        with tempfile.TemporaryDirectory() as tmp:
            i, s = Path(tmp) / "m.i", Path(tmp) / "m.s"
            quiet([*build_rom.c_preprocessor_command(row, root / row["source"]), "-o", str(i)])
            quiet([str(build_rom.module_compiler(row)),
                   *[f for f in row["compiler_flags"] if not f.startswith(("-D", "-U"))], str(i), "-o", str(s)])
            policy["input_assembly_sha256"] = sha(s.read_bytes())
    finally:
        build_rom.ROOT = ROOT
    return {**row, "compiler_data_policy": policy}


def quiet(args):
    done = subprocess.run(args, capture_output=True, text=True)
    if done.returncode:
        raise subprocess.CalledProcessError(done.returncode, args, done.stdout, done.stderr)


class Stage:
    """A copy of the tree to compile in. The checkout changes only when all is well."""

    def __init__(self, tree, directory):
        self.tree, self.root, self.current = tree, directory, {}
        for top in STAGED:
            shutil.copytree(tree.root / top, directory / top,
                            ignore=shutil.ignore_patterns("__pycache__"))

    def put(self, files):
        for path in set(self.current) - set(files):
            (self.root / path).write_text(self.tree.read(path))
        for path, text in files.items():
            if self.current.get(path) != text:
                (self.root / path).write_text(text)
        self.current = dict(files)


def settle(tree, names, local, stage, jobs, say):
    """Find a plan whose every module compiles to the same code as before.

    A name can change the code in principle: GCSE in gcc 2.95 hashes symbol names (the
    text, with a leading '*' when set with __asm__) and numbers its pseudo registers in
    hash order. No case is known. A module in which it matters keeps the old link name.
    """
    build_rom.run = quiet
    keep, views, tries, before = {}, set(), {}, {}
    while True:
        plan = Plan(tree, names, local, keep, views)
        changed = set(plan.files)
        modules = [m for m in tree.modules if m["name"] in plan.affected
                   or changed & set(tree.closure[m["name"]])]
        stage.put(plan.files)
        new = [m for m in modules if m["name"] not in before]
        before.update(Compiler(tree.root, jobs).signatures(new))
        todo = [with_functions(tree, plan, m, names, keep) for m in modules]
        plan.policies = {}
        for i, (m, row) in enumerate(zip(modules, todo)):
            if isinstance(row.get("compiler_data_policy"), dict):
                todo[i] = renamed_policy(
                    stage.root, tree, m, row, {a: n for a, n in names.items()
                                               if keep.get((m["name"], a)) != "old"})
                plan.policies[m["name"]] = todo[i]["compiler_data_policy"]
        compiled = Compiler(stage.root, jobs).signatures(todo)
        after = {m["name"]: compiled[n["name"]] for m, n in zip(modules, todo)}
        failed = [m for m in modules if after[m["name"]] != before[m["name"]]]
        say(f"{len(modules)} modules compiled, {len(failed)} differ")
        if not failed:
            return plan, keep, modules
        for m in failed:
            name, result = m["name"], after[m["name"]]
            if isinstance(before[name], str):
                raise RenameError(f"{name} did not compile before the change:\n{before[name]}")
            addresses = sorted({a for a in names if mentions(tree, m, a)})
            if isinstance(result, str):
                twice = {(name, a) for a in addresses if len(idents(tree, m, a)) > 1}
                if not twice - views:
                    raise RenameError(f"{m['source']} no longer compiles:\n{result}")
                views |= twice
                say(f"  {m['source']}: two declarations of one address have different types; "
                    "the second keeps its own name and gets a label")
                continue
            if name not in tries:
                one = [{a: how} for how in ("label", "old") for a in addresses]
                tries[name] = iter(one + [dict.fromkeys(addresses, "old")])
            for a in addresses:
                keep.pop((name, a), None)
            choice = next(tries[name], None)
            if choice is None:
                raise RenameError(f"{m['source']}: the code changes, and not because of a name")
            keep.update({(name, a): how for a, how in choice.items()})
            say(f"  {m['source']}: the name changes the code; trying "
                + ", ".join(f"{how} for {names[a]}" for a, how in choice.items()))


def idents(tree, m, address):
    labels = tree.labels(m)
    words = set().union(*(tree.source(p).words for p in tree.closure[m["name"]]))
    found = {n for n in words if n not in labels and tree.lookup(m, n) == address}
    return found | {n for n, links in labels.items() if address in {tree.lookup(m, x) for x in links}}


def mentions(tree, m, address):
    if not hasattr(tree, "_mentions"):
        tree._mentions = {}
    key = (m["name"], address)
    if key not in tree._mentions:
        tree._mentions[key] = bool(idents(tree, m, address))
    return tree._mentions[key]


def with_functions(tree, plan, m, names, keep):
    """The module's manifest row with its functions renamed."""
    row = {**m, "functions": [dict(f) for f in m["functions"]]}
    for f in row["functions"]:
        address = 0x08000000 + f["offset"]
        link = f.get("link_symbol", row.get("link_symbol", f["name"]))
        if address in names and {f["name"], link} != {names[address]} \
                and (m["name"], address) not in plan.settled:
            old = f["name"]
            f["name"] = names[address]
            f.pop("link_symbol", None)         # the object now has the real name
            row.pop("link_symbol", None)
            if keep.get((m["name"], address)) == "old":
                f["link_symbol"] = link
            if row["name"] == old or len(row["functions"]) == 1:
                row["name"] = names[address]
    if row.get("external_symbols", True):
        # Names that the shared file binds but this module has from elsewhere.
        shared, own = plan.bindings(rename_plan.SHARED), tree.own(row)
        extra = plan.bindings(row["external_symbol_supplement"]) if "external_symbol_supplement" in row else {}
        old, ours = m.get("external_exclude_symbols", []), set(names.values())
        now = {n for n in old if n not in plan.retired and (n not in ours or n in own)}
        now |= {n for n in {*own, *extra} & ours if n in shared}
        if now != set(old):
            row["external_exclude_symbols"] = [n for n in old if n in now] + sorted(now - set(old))
    return row


# --- everything that is not source ------------------------------------------

def dump(path, data, text):
    """Write JSON back in the format the file already has."""
    first = re.match(r"[{\[]\n( +)", text)
    compact = None if first else (",", ":")
    return json.dumps(data, indent=len(first[1]) if first else None, separators=compact,
                      ensure_ascii="\\u" in text or text.isascii()) + ("\n" if text.endswith("\n") else "")


class Companions:
    """Manifests, indexes and docs: new texts for all of them."""

    def __init__(self, tree, plan, names, keep, moves):
        self.tree, self.plan, self.names, self.keep, self.moves = tree, plan, names, keep, moves
        self.root = tree.root
        self.files, self.deleted = {}, []
        self.module_names, self.function_names = {}, {}
        self._sources()
        self._config()
        self._other_manifests()
        self._prose()
        self._index()

    def text(self, path):
        if path in self.files:
            return self.files[path]
        return (self.root / path).read_text()

    def json(self, path, change):
        text = self.text(path)
        data = json.loads(text)
        change(data)
        self.files[path] = dump(path, data, text)

    def finish(self, path, text, move=True):
        """Notes in a source: paths of moved files, and the address, so it can be searched."""
        text = self.paths(text)
        missing = []
        for m in self.tree.by_source.get(path, []):
            for f in m["functions"]:
                a = 0x08000000 + f["offset"]
                if a in self.names and not re.search(f"{a:08x}", text, re.I):
                    missing.append(f"/* 0x{a:08X} {self.names[a]} */\n")
        for line in reversed(missing):
            text = Plan.after_notice(text, line)
        return text

    def paths(self, text):
        for old, new in self.moves.items():
            if old in text:
                text = re.sub(r"(?<![\w/])" + re.escape(old) + r"(?![\w.])", new, text)
        return text

    def _sources(self):
        for path in {*self.plan.files, *self.moves,
                     *(m["source"] for a in self.names if a in self.tree.owner
                       for m in [self.tree.owner[a][0]])}:
            text = self.plan.files.get(path, self.tree.read(path))
            if path.startswith(("src/", "include/")):
                text = self.finish(path, text)
            target = self.moves.get(path, path)
            if target != path:
                self.deleted.append(path)
            self.files[target] = text

    def _config(self):
        t = self.tree
        config = json.loads(self.text("config/completed-build.json"))
        taken = Counter()
        for i, m in enumerate(config["modules"]):
            new = with_functions(t, self.plan, m, self.names, self.keep)
            if new["name"] != m["name"]:
                self.module_names[m["name"]] = new["name"]
            for f, g in zip(m["functions"], new["functions"]):
                if f["name"] != g["name"]:
                    self.function_names[f["name"]] = g["name"]
            new["source"] = self.moves.get(m["source"], m["source"])
            if m["name"] in self.plan.policies:
                new["compiler_data_policy"] = self.plan.policies[m["name"]]
            config["modules"][i] = new
            taken[new["name"]] += 1
        double = [n for n, k in taken.items() if k > 1]
        if double:
            raise RenameError("two modules would have one name: " + ", ".join(double))
        self.files["config/completed-build.json"] = dump("", config, self.text("config/completed-build.json"))
        self.config = config

    def _other_manifests(self):
        source = {m["name"]: m["source"] for m in self.config["modules"]}
        rename = self.module_names.get

        def rows(data):
            for r in data["modules"]:
                r["name"] = rename(r["name"], r["name"])
                if "source" in r and r["name"] in source:
                    r["source"] = source[r["name"]]
                if "domain" in r:
                    domain = str(Path(r["source"]).parent.relative_to("src"))
                    if r["domain"] != domain and r["source"] in self.moves.values():
                        r["domain"], r["basis"] = domain, "caller_and_sibling_evidence"
        self.json("config/source-layout.json", rows)
        self.json("data/completed-module-hashes.json", rows)

        def pointers(data):
            for table in data["tables"]:
                table["pointers"] = {o: self.function_names.get(n, n) for o, n in table["pointers"].items()}
                table["consumers"] = [self.moves.get(p, p) for p in table["consumers"]]
                table["evidence"] = self.paths(self.prose(table["evidence"]))
        self.json("config/shiftable-code-pointers.json", pointers)
        by_address = {0x08000000 + f["offset"]: f["name"] for m in self.config["modules"] for f in m["functions"]}

        def catalogue(data):
            for f in data["functions"]:
                a = int(f["address"], 16)
                if a in self.names and a in by_address and f["name"] != by_address[a]:
                    f["aliases"] = sorted({*f.get("aliases", []), f["name"]})
                    f["name"] = by_address[a]
        self.json("data/functions.json", catalogue)
        lines = self.text("data/functions.csv").splitlines(keepends=True)
        for i, line in enumerate(lines[1:], 1):
            cell = line.split(",")
            a = int(cell[3], 16)
            if a in self.names and a in by_address:
                cell[1] = by_address[a]
                lines[i] = ",".join(cell)
        self.files["data/functions.csv"] = "".join(lines)
        for path in ("data/pin-census.json", "data/source-purity.json"):
            self.files[path] = self.paths(self.text(path))

    def prose(self, text):
        return WORD.sub(lambda m: self.words.get(m.group(), m.group()), text)

    @property
    def words(self):
        return {**self.plan.globals, **self.module_names}

    def _prose(self):
        known = {*self.words}
        for top in PROSE:
            base = self.root / top
            for p in [base] if base.is_file() else sorted(base.rglob("*")):
                path = str(p.relative_to(self.root))
                inside = top in ("src", "undone")
                if p.suffix not in ((".md", ".c") if inside else (".md",)) or NOT_PROSE.search(path) \
                        or (top == "src" and p.suffix == ".c") or "__pycache__" in path:
                    continue
                text = p.read_text()
                new = self.prose(text) if known & set(WORD.findall(text)) else text
                new = self.paths(new)
                if new != text:
                    self.files[path] = new
        for path, source in list(self.tree.cache.items()):
            # a comment that only mentions a moved file
            if path not in self.files and path not in self.deleted and path.endswith((".c", ".h")):
                new = self.paths(source.text)
                if new != source.text:
                    self.files[path] = new

    def _index(self):
        """src/completed-index.json and the import ledger follow names, paths and hashes."""
        source = {m["name"]: m for m in self.config["modules"]}
        digests = {}

        def digest(path):
            if path not in digests:
                digests[path] = sha(self.files[path].encode() if path in self.files
                                    else (self.root / path).read_bytes())
            return digests[path]

        def index(data):
            for r in data["modules"]:
                r["name"] = self.module_names.get(r["name"], r["name"])
                r["source"] = source[r["name"]]["source"]
                if "source_sha256" in r:
                    r["source_sha256"] = digest(r["source"])
            paths = {self.moves.get(f["path"], f["path"]) for f in data["files"]}
            paths |= {self.moves.get(p, p) for files in self.tree.closure.values() for p in files}
            paths |= {p for p in self.files if p.startswith(("src/", "include/", "asm/"))
                      and p.endswith((".c", ".h", ".s"))}
            data["files"] = [{"path": p, "sha256": digest(p)} for p in sorted(paths)]
        self.json("src/completed-index.json", index)

        def imports(data):
            for e in data["entries"]:
                if "module" in e:
                    e["module"] = self.module_names.get(e["module"], e["module"])
                    m = source[e["module"]]
                else:
                    e["name"] = self.module_names.get(e["name"], e["name"])
                    m = source[e["name"]]
                e["source"] = m["source"]
                e["source_sha256"] = digest(m["source"])
                a = e.get("source_layout_adaptation")
                if a and a["current_source_sha256"] != e["source_sha256"]:
                    raw = self.files[m["source"]] if m["source"] in self.files else \
                        (self.root / m["source"]).read_text()
                    a["current_source_sha256"] = e["source_sha256"]
                    a["current_body_sha256"] = sha(raw.split(" */\n", 1)[1].encode())
        self.json("data/upstream-imports.json", imports)
        text = self.text("data/upstream-imports.csv")
        rows = list(csv.DictReader(io.StringIO(text)))
        by_entry = {e["entry"]: e for e in json.loads(self.files["data/upstream-imports.json"])["entries"]}
        out = io.StringIO()
        writer = csv.DictWriter(out, rows[0].keys(), lineterminator="\n")
        writer.writeheader()
        for r in rows:
            e = by_entry[r["entry"]]
            r["source"] = e["source"]
            if "source_sha256" in r:
                r["source_sha256"] = e["source_sha256"]
            writer.writerow(r)
        self.files["data/upstream-imports.csv"] = out.getvalue()


# --- commands ---------------------------------------------------------------

def requests(rows, tree):
    names = {int(r["address"], 16): r["name"] for r in rows if r["kind"] != "local"}
    local = []
    for r in rows:
        if r["kind"] == "local":
            paths = [r["file"]] if r["file"] else [
                tree.owner[int(a, 16)][0]["source"] for a in r["address"].split()]
            local += [(p, r["old"], r["name"]) for p in dict.fromkeys(paths)]
    moves = {}
    for r in rows:
        if r["kind"] == "function" and r["file"]:
            old = tree.owner[int(r["address"], 16)][0]["source"]
            if old != r["file"]:
                moves[old] = r["file"]
    for old in moves:
        beside = [n for n in rename_plan.INCLUDE.findall(tree.read(old))
                  if tree.exists(str(Path(old).parent / n))]
        if beside:
            raise RenameError(f"{old} includes {beside[0]} from its own directory; "
                              "include it by its path under include/ before moving the file")
    return names, local, moves


def former_names(tree, address):
    """What an address was called, to store in the list: link names and manifest names."""
    found = set()
    for table in (tree.shared, tree.script, *tree.supplements.values()):
        found |= {n for n, row in table.items() if rename_plan.entry_of(*row, tree.entries) == address}
    if address in tree.owner:
        m, f = tree.owner[address]
        found |= {f["name"], *([m["name"]] if len(m["functions"]) == 1 else [])}
        found |= {i for i in idents(tree, m, address)}
    return found


def command_check(args):
    tree = Tree(ROOT)
    rows = read_lists()
    check_rows(rows, tree)
    requests(rows, tree)
    done = sum(r["kind"] == "function" and tree.owner[int(r["address"], 16)][1]["name"] == r["name"]
               for r in rows)
    total = Counter(r["kind"] for r in rows)
    print(f"{len(rows)} names in the lists ({', '.join(f'{k}: {n}' for k, n in total.items())}); "
          f"{done} functions already have theirs")


def fitting(rows, tree):
    """The rows that make sense in another tree: it may lack a function or a header."""
    kept = []
    for r in rows:
        if r["kind"] == "local":
            r["address"] = " ".join(a for a in r["address"].split() if int(a, 16) in tree.owner)
            fits = bool(r["address"]) or bool(r["file"]) and tree.exists(r["file"])
        else:
            fits = r["kind"] == "data" or int(r["address"], 16) in tree.owner
        if fits:
            kept.append(r)
        else:
            print(f"note: {r['where']}: {r['name']}: not in this tree")
    return kept


def command_apply(args):
    root = args.tree.resolve()
    tree = Tree(root)
    rows = read_lists()
    if root != ROOT:
        rows = fitting(rows, tree)
    check_rows(rows, tree)
    names, local, moves = requests(rows, tree)
    with tempfile.TemporaryDirectory(prefix="names-") as tmp:
        stage = Stage(tree, Path(tmp) / "tree")
        plan, keep, modules = settle(tree, names, local, stage, args.jobs, print)
    after = Companions(tree, plan, names, keep, moves)
    for path in [p for p, text in after.files.items()
                 if (root / p).is_file() and (root / p).read_text() == text]:
        del after.files[path]
    lists = defaultdict(list)
    for r in rows:
        if r["kind"] != "local":
            a = int(r["address"], 16)
            r["old"] = " ".join(sorted({*r["old"].split(), *former_names(tree, a)} - {r["name"]}))
        lists[r["list"]].append(r)
    for note in plan.notes:
        print("note:", note)
    for (name, a), how in sorted(keep.items()):
        print(f"note: {name}: {names[a]} keeps its old link name ({how})")
    print(f"{len(after.files)} files change, {len(moves)} move"
          + (" (dry run, nothing written)" if args.dry_run else ""))
    if args.dry_run:
        for path in sorted(after.files):
            print("  " + path)
        return
    for old in after.deleted:
        (root / moves[old]).parent.mkdir(parents=True, exist_ok=True)
        subprocess.run(["git", "-C", str(root), "mv", old, moves[old]], check=True)
    for path, text in after.files.items():
        (root / path).parent.mkdir(parents=True, exist_ok=True)
        (root / path).write_text(text)
    for name, table in lists.items() if root == ROOT else ():
        write_list(ROOT / LISTS / name, table)


def command_find(args):
    tree = Tree(ROOT)
    rows = read_lists()
    for what in args.what:
        found = set()
        if re.fullmatch(r"(0x)?[0-9a-fA-F]{6,8}", what):
            found.add(int(what, 16) & ~1 if int(what, 16) & ~1 in tree.owner else int(what, 16))
        for r in rows:
            if r["kind"] != "local" and what in (r["name"], *r["old"].split()):
                found.add(int(r["address"], 16))
        for a, (m, f) in tree.owner.items():
            if what in (f["name"], m["name"]):
                found.add(a)
        for table in (tree.shared, tree.script, *tree.supplements.values()):
            if what in table:
                e = rename_plan.entry_of(*table[what], tree.entries)
                found.add(e[1] if isinstance(e, tuple) else e)
        if not found:
            print(f"{what}: not found")
        for a in sorted(found):
            row = next((r for r in rows if r["kind"] != "local" and int(r["address"], 16) == a), None)
            if a in tree.owner:
                m, f = tree.owner[a]
                print(f"0x{a:08X} {f['name']}  {f['size']} bytes  {m['source']}")
            else:
                print(f"0x{a:08X} " + (row["name"] if row else "data, no reviewed name"))
            others = sorted(former_names(tree, a) | set(row["old"].split() if row else ()))
            print("  names: " + " ".join(others))
            if row:
                print(f"  {row['confidence']}: {row['evidence']}")


def command_todo(args):
    """Functions of a range without a reviewed name, with the functions that use them."""
    tree = Tree(ROOT)
    reviewed = {int(r["address"], 16) for r in read_lists() if r["kind"] != "local"}
    wanted = [a for a in sorted(tree.owner) if args.start <= a < args.end and a not in reviewed
              and not tree.owner[a][1]["name"].startswith("Compiler")]
    users = defaultdict(set)
    for m in tree.modules:
        words = set(WORD.findall(tree.read(m["source"])))
        for n in words:
            a = tree.lookup(m, n)
            if isinstance(a, int) and a in tree.owner and tree.owner[a][0] is not m:
                users[a].add(m["name"])
    for a in wanted:
        m, f = tree.owner[a]
        who = sorted(users[a])
        print(f"0x{a:08X} {f['size']:5} {f['name']}  {m['source']}\n      used by: "
              + (", ".join(who[:6]) + (f" and {len(who) - 6} more" if len(who) > 6 else "") or "-"))
    print(f"{len(wanted)} functions")


def command_verify(args):
    """The proof on whole images: the linked build, and the exact build."""
    work = args.work.resolve()
    if work.is_relative_to(ROOT):
        raise RenameError("the work directory holds ROM images: keep it outside the checkout")
    work.mkdir(parents=True, exist_ok=True)
    rom = str(args.input.resolve())
    image = work / "image.gba"

    def run(title, command):
        log = work / (title.replace(" ", "-") + ".log")
        with log.open("w") as f:
            done = subprocess.run([sys.executable, *command], stdout=f, stderr=subprocess.STDOUT, cwd=ROOT)
        if done.returncode:
            raise RenameError(f"{title} failed, see {log}")
    run("linked build", ["tools/build_shiftable.py", "--layout", "retail", "--input", rom, "--output",
                         str(image), "--jobs", str(args.jobs)])
    if image.read_bytes() != args.input.read_bytes():
        raise RenameError("the linked build is not the retail ROM")
    print("build_shiftable --layout retail: identical to the retail ROM")
    image.unlink()
    if args.exact:
        report = work / "exact.json"
        report.unlink(missing_ok=True)
        run("exact build", ["tools/build_completed.py", "--input", rom, "--output", str(image),
                            "--report", str(report), "--jobs", str(args.jobs)])
        if image.read_bytes() != args.input.read_bytes():
            raise RenameError("the exact build is not the retail ROM")
        print(f"build_completed: identical to the retail ROM; now refresh the metadata with {report}")
        image.unlink()


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = p.add_subparsers(dest="command", required=True)
    commands.add_parser("check")
    sub = commands.add_parser("find")
    sub.add_argument("what", nargs="+", help="address, or any present or former name")
    sub = commands.add_parser("todo")
    sub.add_argument("start", type=lambda v: int(v, 16))
    sub.add_argument("end", type=lambda v: int(v, 16))
    sub = commands.add_parser("apply")
    sub.add_argument("--dry-run", action="store_true")
    sub.add_argument("--tree", type=Path, default=ROOT, metavar="DIR",
                     help="another checkout to apply this checkout's lists to, before a merge")
    sub.add_argument("--jobs", type=int, default=2)
    sub = commands.add_parser("verify")
    sub.add_argument("--input", type=Path, required=True, help="private retail US ROM")
    sub.add_argument("--work", type=Path, required=True, help="directory outside the checkout")
    sub.add_argument("--exact", action="store_true", help="also run the exact build (some minutes)")
    sub.add_argument("--jobs", type=int, default=2)
    args = p.parse_args()
    try:
        globals()["command_" + args.command](args)
    except RenameError as error:
        raise SystemExit(f"error: {error}")


if __name__ == "__main__":
    main()
