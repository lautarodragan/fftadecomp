#!/usr/bin/env python3
"""Create, edit and build mods. The checkout itself is never changed.

  python3 tools/mod.py new my-mod          start mods/my-mod/
  python3 tools/mod.py open my-mod         make an editable copy in build/mods/my-mod/
  python3 tools/mod.py build my-mod --working --input ROM --output OUT.gba
  python3 tools/mod.py save my-mod         store your edits in mods/my-mod/
  python3 tools/mod.py build my-mod --input ROM --output OUT.gba

See docs/modding.md.
"""
import argparse
import difflib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
MODS = ROOT / "mods"
TREE = ("src", "include", "asm", "config", "tools")      # what a build reads
EDITABLE = ("src", "include")                            # what a mod may change
PATCH = "mod.patch"
BASE = ".base"
README = """# {name}

What the mod does, in one or two sentences.
"""


class ModError(Exception):
    pass


def check_name(name):
    if not re.fullmatch(r"[a-z0-9][a-z0-9-]*", name):
        raise ModError("use lower-case letters, digits and hyphens for the mod name")
    return name


def copy_tree(destination, root=ROOT):
    for top in TREE:
        shutil.copytree(root / top, destination / top,
                        ignore=shutil.ignore_patterns("__pycache__"))


def apply_patch(patch, tree):
    """git apply checks the context of every change and writes all or nothing."""
    environment = {**os.environ, "GIT_CEILING_DIRECTORIES": str(tree.parent)}
    done = subprocess.run(["git", "apply", "--whitespace=nowarn", str(patch.resolve())],
                          cwd=tree, env=environment, capture_output=True, text=True)
    if done.returncode:
        raise ModError("the source has changed where this mod edits it:\n" + done.stderr.strip())


def patched_files(text):
    files = re.findall(r"^\+\+\+ b/(\S+)", text, re.M)
    for name in files:
        if Path(name).parts[0] not in EDITABLE or ".." in Path(name).parts:
            raise ModError(f"a mod may only change src/ and include/, not {name}")
    return files


def prepare(name, destination, root=ROOT):
    """Copy the tree into destination and put the mod on top of it."""
    source = root / "mods" / name
    if not source.is_dir():
        raise ModError(f"there is no mods/{name}/; start it with: tools/mod.py new {name}")
    patch = source / PATCH
    changed = patched_files(patch.read_text()) if patch.is_file() else []
    copy_tree(destination, root)
    if changed:
        apply_patch(patch, destination)
    added = destination / "src/mods" / name
    added.mkdir(parents=True)
    for path in sorted(source.glob("*.[ch]")):
        shutil.copyfile(path, added / path.name)
    return changed


def added_modules(name, tree):
    return [{"name": "mod_" + re.sub(r"\W", "_", f"{name}_{p.stem}"),
             "source": str(p.relative_to(tree))}
            for p in sorted((tree / "src/mods" / name).glob("*.c"))]


def source_files(tree):
    return {str(p.relative_to(tree)): p for top in EDITABLE for p in (tree / top).rglob("*")
            if p.is_file() and not str(p.relative_to(tree)).startswith("src/mods/")}


def make_patch(original, edited):
    """Unified diff of src/ and include/, in the format git apply reads."""
    old, new = source_files(original), source_files(edited)
    rows = []
    for name in sorted(set(old) | set(new)):
        before = old[name].read_bytes() if name in old else None
        after = new[name].read_bytes() if name in new else None
        if before == after:
            continue
        if before is None or after is None:
            raise ModError(f"{name} was added or removed: put new files in src/mods/, "
                           "and keep the original ones")
        a, b = (x.decode().splitlines(keepends=True) for x in (before, after))
        rows.append(f"diff --git a/{name} b/{name}\n")
        for line in difflib.unified_diff(a, b, "a/" + name, "b/" + name):
            rows.append(line if line.endswith("\n") else line + "\n\\ No newline at end of file\n")
    return "".join(rows)


def working_copy(name):
    return ROOT / "build/mods" / name


def command_new(args):
    path = MODS / args.name
    if path.exists():
        raise ModError(f"mods/{args.name}/ already exists")
    path.mkdir(parents=True)
    (path / "README.md").write_text(README.format(name=args.name))
    print(f"created mods/{args.name}/ - next: python3 tools/mod.py open {args.name}")


def command_open(args):
    path = working_copy(args.name)
    if path.exists():
        raise ModError(f"{path} already exists; delete it yourself if you do not need it")
    path.mkdir(parents=True)
    # The unmodified sources this copy started from: "save" compares with these,
    # so updating the checkout meanwhile does not leak into the mod.
    for top in EDITABLE:
        shutil.copytree(ROOT / top, path / BASE / top)
    prepare(args.name, path)
    print(f"edit the sources in {path}/src\nnew .c files go in {path}/src/mods/{args.name}/")


def command_save(args):
    path, target = working_copy(args.name), MODS / args.name
    if not path.is_dir():
        raise ModError(f"no working copy; make one with: tools/mod.py open {args.name}")
    patch = make_patch(path / BASE, path)
    files = {p.name: p.read_bytes() for p in (path / "src/mods" / args.name).glob("*.[ch]")}
    target.mkdir(parents=True, exist_ok=True)
    for stale in target.glob("*.[ch]"):
        if stale.name not in files:
            stale.unlink()
    for name, data in files.items():
        (target / name).write_bytes(data)
    (target / PATCH).write_text(patch) if patch else (target / PATCH).unlink(missing_ok=True)
    print(f"saved mods/{args.name}/: {len(patched_files(patch))} changed, {len(files)} added files")


def command_build(args):
    for path in (args.output, args.elf, args.report, args.address_map):
        if path and path.resolve().is_relative_to(ROOT):
            raise ModError("the ROM holds the game's data: write it outside the checkout")
    with tempfile.TemporaryDirectory(prefix="ffta-mod-") as tmp:
        tree = Path(tmp) / "tree"
        if args.working:
            tree = working_copy(args.name)
            if not tree.is_dir():
                raise ModError(f"no working copy; make one with: tools/mod.py open {args.name}")
        else:
            tree.mkdir()
            prepare(args.name, tree)
        command = [sys.executable, str(tree / "tools/build_shiftable.py"),
                   "--build-dir", str(ROOT / "build"), "--input", str(args.input.resolve()),
                   "--output", str(args.output.resolve()), "--jobs", str(args.jobs),
                   "--layout", args.layout]
        for option, value in (("--elf", args.elf), ("--report", args.report),
                              ("--address-map", args.address_map)):
            if value:
                command += [option, str(value.resolve())]
        modules = added_modules(args.name, tree)
        if modules:
            listing = Path(tmp) / "added.json"
            listing.write_text(json.dumps(modules))
            command += ["--add", str(listing)]
        done = subprocess.run(command, stdout=subprocess.PIPE, text=True)
        if done.returncode:
            raise ModError("nothing was written")
        report = json.loads(done.stdout)
        print(f"changed functions: {', '.join(report['edited_modules']) or 'none'}\n"
              f"added files: {', '.join(report['added_modules']) or 'none'}\n"
              f"wrote {args.output}")


def main():
    p = argparse.ArgumentParser(description=__doc__,
                                formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = p.add_subparsers(dest="command", required=True)
    for name, function in (("new", command_new), ("open", command_open),
                           ("save", command_save), ("build", command_build)):
        sub = commands.add_parser(name)
        sub.set_defaults(function=function)
        sub.add_argument("name")
    sub.add_argument("--input", type=Path, required=True, help="your retail US ROM")
    sub.add_argument("--output", type=Path, required=True, help="the modified ROM")
    sub.add_argument("--working", action="store_true", help="build the working copy")
    sub.add_argument("--layout", choices=("moved", "retail"), default="moved",
                     help="retail: keep original addresses, for edits that do not grow")
    sub.add_argument("--elf", type=Path, help="symbols for a debugger")
    sub.add_argument("--report", type=Path)
    sub.add_argument("--address-map", type=Path)
    sub.add_argument("--jobs", type=int, default=2)
    args = p.parse_args()
    try:
        check_name(args.name)
        args.function(args)
    except ModError as error:
        raise SystemExit(f"error: {error}")


if __name__ == "__main__":
    main()
