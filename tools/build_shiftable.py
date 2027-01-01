#!/usr/bin/env python3
"""Build a ROM whose code can move: edit or grow a function and it still links.

All selected modules are linked together once, in one symbol namespace. The
resources stay at their retail addresses and come from the private input ROM.
See docs/shiftable-build.md. The exact build (tools/build_completed.py) remains
the reference; this one proves itself against it with --layout retail.
"""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import tempfile
import time

import build_rom
import elf32
import shiftable_link as link
import shiftable_objects as objects

ROOT = objects.ROOT
POINTERS = ROOT / "config/shiftable-code-pointers.json"


def load_pointers(path=POINTERS):
    """([(rom offset, function)], {reviewed coincidence offsets}, [retained ranges])"""
    data = json.loads(path.read_text())
    pointers = [(int(o, 16), name) for t in data["tables"] for o, name in t["pointers"].items()]
    skip = {int(o, 16) for group in data["coincidences"] for o in group["offsets"]}
    retained = [(int(r["start"], 16), int(r["end"], 16)) for r in data["retained_code"]]
    if len({o for o, _ in pointers}) != len(pointers):
        raise ValueError("duplicate pointer location")
    return pointers, skip, retained


def load_program(config, extra, reference, jobs, cache):
    builder = objects.ObjectBuilder(cache)
    everything = config["modules"] + extra
    for m in extra:
        if set(m) - {"name", "source", "kind", "compiler_flags", "external_symbol_supplement"}:
            raise SystemExit(f"{m.get('name')}: unknown field in the added module")
        m.setdefault("kind", "c")
        m.setdefault("compiler_flags", ["-O2", "-mthumb-interwork"])
    compiled = builder.build_all(everything, jobs)
    modules = []
    for m in everything:
        row = link.Module(m["name"], m.get("offset"), m.get("size", 0),
                          elf32.read(compiled[m["name"]]), m, m.get("link_address"))
        row.edited = row.offset is not None and not link.masked_equal(row, reference)
        modules.append(row)
    bindings = objects.Bindings()
    return link.Program(modules, lambda m, name: bindings.lookup(m.config, name)), builder


def run_link(program, placement, work, elf_path):
    number = {m.name: i for i, m in enumerate(program.modules)}

    def filename(m):
        return f"o/{number[m.name]:05d}.o"
    (work / "link.ld").write_text(link.linker_script(program, placement, filename))
    command = ["arm-none-eabi-ld", "-T", "link.ld", "-e", "0", "--no-warn-rwx-segments",
               "--no-check-sections", "-Map", "link.map", "-o", "linked.elf", "@objects.txt"]
    (work / "objects.txt").write_text("\n".join(filename(m) for m in program.modules) + "\n")
    done = subprocess.run(command, cwd=work, capture_output=True, text=True)
    if done.returncode:
        raise SystemExit("link failed:\n" + "\n".join(done.stderr.splitlines()[:30]))
    if elf_path:
        elf_path.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(work / "linked.elf", elf_path)
    return elf32.read((work / "linked.elf").read_bytes())


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--input", required=True, type=Path, help="private retail US ROM")
    p.add_argument("--output", type=Path, help="ROM to write, outside the checkout")
    p.add_argument("--report", type=Path, help="JSON report, outside the checkout")
    p.add_argument("--elf", type=Path, help="keep the linked ELF (symbols for a debugger)")
    p.add_argument("--address-map", type=Path,
                   help="write 'retail new size' per module, for comparing memory dumps")
    p.add_argument("--layout", choices=("moved", "retail"), default="moved",
                   help="retail: original addresses, must reproduce the input ROM")
    p.add_argument("--shift", type=lambda v: int(v, 0), default=link.DEFAULT_SHIFT)
    p.add_argument("--random-padding", type=int, metavar="SEED",
                   help="insert seeded random gaps between functions (test build)")
    p.add_argument("--max-padding", type=int, default=64)
    p.add_argument("--add", type=Path, help="JSON list of added modules: name, source")
    p.add_argument("--build-dir", type=Path, help="toolchain and object cache (default: build/)")
    p.add_argument("--jobs", type=int, default=2, choices=(1, 2, 3, 4))
    args = p.parse_args()
    if args.build_dir:
        build_rom.BUILD_ROOT = args.build_dir.resolve()
    for path in (args.output, args.report, args.elf, args.address_map):
        if path and path.resolve().is_relative_to(ROOT):
            p.error("outputs contain retail data and must be outside the checkout")
    started = time.monotonic()
    reference = args.input.read_bytes()
    config = objects.load_config()
    if hashlib.sha256(reference).hexdigest() != config["sha256"]:
        p.error("wrong ROM revision: expected the original US AFXE image")
    extra = json.loads(args.add.read_text()) if args.add else []
    names, skip, retained = load_pointers()
    cache = build_rom.BUILD_ROOT / "shiftable"
    program, builder = load_program(config, extra, reference, args.jobs, cache / "objects")

    # Name every function the resources point at, then resolve all references.
    pointers, renamed = [], []
    for offset, name in names:
        word = int.from_bytes(reference[offset:offset + 4], "little")
        symbol = program.code_symbol(word, True) if word & 1 else None
        if symbol is None:
            raise SystemExit(f"{offset:#x}: listed pointer to {name} is not a code pointer")
        pointers.append((offset, name, symbol))
        module, entry = program.entries[(word & ~1) - link.ROM_BASE]
        here = {s.name for s in module.obj.symbols if s.value == entry.value}
        if name not in here:           # the location decides; the name documents it
            renamed.append(f"{offset:#x}: {name} is now {entry.name}")
    relocatable = program.resolve()
    if args.layout == "retail":
        placement = link.retail_layout(program)
    else:
        placement = link.moved_layout(program, args.shift, args.random_padding, args.max_padding)

    with tempfile.TemporaryDirectory(prefix="link-", dir=cache) as tmp:
        work = Path(tmp)
        (work / "o").mkdir()
        for i, m in enumerate(program.modules):
            (work / f"o/{i:05d}.o").write_bytes(relocatable[m.name])
        linked = run_link(program, placement, work, args.elf)
    image = link.compose(reference, linked, program, placement, retained)
    patched = link.apply_pointers(image, reference, pointers, program, link.linked_addresses(linked))
    stale = [] if args.layout == "retail" else link.stale_references(image, program, placement, skip, retained)
    edited = [m.name for m in program.modules if m.edited]
    differing = []
    if args.layout == "retail" and bytes(image) != reference:
        at = 0
        while len(differing) < 50:
            at = next((i for i in range(at, len(image)) if image[i] != reference[i]), None)
            if at is None:
                break
            m = program.module_at(at)
            differing.append(f"{at:#x} " + (m.name if m else "outside the modules"))
            at = m.offset + m.size if m else at + 4
    report = {
        "schema": "shiftable-build-v1", "layout": args.layout,
        "shift": args.shift if args.layout == "moved" else 0,
        "random_padding_seed": args.random_padding,
        "modules": len(program.modules), "edited_modules": edited,
        "added_modules": [m["name"] for m in extra],
        "references": dict(sorted(program.counts.items())),
        "interior_references": [f"{a:#010x} {n}+{o:#x}" for a, n, o in sorted(set(program.interior))],
        "short_branch_pairs": sorted(set(program.glued)),
        "fixed_distance_pairs": sorted(set(program.rigid)),
        "resource_pointers_patched": patched,
        "renamed_pointer_targets": renamed,
        "stale_references": [[k, hex(o), hex(v)] for k, o, v in stale],
        "objects_compiled": builder.misses, "objects_reused": builder.hits,
        "differing": differing,
        "identical_to_retail": bytes(image) == reference,
        "output_sha256": hashlib.sha256(image).hexdigest(),
        "elapsed_seconds": round(time.monotonic() - started, 1),
    }
    print(json.dumps({k: v if k != "stale_references" else v[:20] for k, v in report.items()}, indent=2))
    if args.report:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps(report, indent=2) + "\n")
    if args.address_map:
        args.address_map.parent.mkdir(parents=True, exist_ok=True)
        args.address_map.write_text("".join(
            f"{link.ROM_BASE + m.offset:08x} {placement[m.name]:08x} {m.size:x}\n"
            for m in program.retail))
    if args.layout == "retail" and not edited and not report["identical_to_retail"]:
        raise SystemExit("the retail layout must reproduce the retail ROM; nothing written")
    if stale:
        raise SystemExit(f"{len(stale)} references still use retail code addresses; nothing written")
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_bytes(image)


if __name__ == "__main__":
    try:
        main()
    except link.LinkError as error:
        raise SystemExit(f"build failed: {error}")
    except subprocess.CalledProcessError as error:
        raise SystemExit(f"build failed: {Path(error.cmd[0]).name} reported the errors above")
