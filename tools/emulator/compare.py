#!/usr/bin/env python3
"""Play input scripts on two ROMs at once and report every difference.

  sh tools/emulator/build.sh
  python3 tools/emulator/compare.py --reference ffta-us.gba --rom modified.gba \\
      --address-map modified.map --work /outside/the/checkout new-game

See README.md next to this file.
"""
import argparse
import json
from pathlib import Path
import random
import subprocess

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
INPUTS = HERE / "inputs"
FUZZ_KEYS = "AAAAAABB^v<>^v<>SsLR"


def expand(lines):
    """Turn press and fuzz into run commands; everything else is for pair.c."""
    for line in lines:
        words = line.split("#", 1)[0].split()
        if not words:
            continue
        if words[0] == "press":                       # press N KEYS [IDLE]
            for _ in range(int(words[1])):
                yield f"run 6 {words[2]}"
                yield f"run {words[3] if len(words) > 3 else 40} -"
        elif words[0] == "fuzz":                      # fuzz SEED N [KEYS]
            rng = random.Random(int(words[1]))
            keys = words[3] if len(words) > 3 else FUZZ_KEYS
            for _ in range(int(words[2])):
                yield f"run {rng.choice((4, 6, 10))} {rng.choice(keys)}"
                yield f"run {rng.choice((4, 20, 40, 60))} -"
        else:
            yield " ".join(words)


def coverage(access, config, pointers):
    """Which functions ran and which resource pointers were read, for ROM A."""
    functions = [f["offset"] for m in config["modules"] for f in m.get("functions", [])]
    tables = []
    for table in pointers["tables"]:
        offsets = [int(o, 16) for o in table["pointers"]]
        tables.append((table["id"], sum(access[o] & 1 for o in offsets), len(offsets)))
    return sum(bool(access[o] & 2) for o in functions), len(functions), tables


def main():
    p = argparse.ArgumentParser(description=__doc__,
                                formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--reference", required=True, type=Path, help="ROM A, the retail game")
    p.add_argument("--rom", required=True, type=Path, help="ROM B")
    p.add_argument("--address-map", required=True, type=Path)
    p.add_argument("--work", required=True, type=Path,
                   help="directory for pictures, states and saves (they hold game data)")
    p.add_argument("--coverage", action="store_true", help="list the resource tables read")
    p.add_argument("inputs", nargs="+", help="names in inputs/, or paths of other scripts")
    args = p.parse_args()
    if args.work.resolve().is_relative_to(ROOT):
        p.error("the work directory must be outside the checkout")
    program = ROOT / "build/emulator/pair"
    if not program.is_file():
        p.error("run tools/emulator/build.sh first")
    args.work.mkdir(parents=True, exist_ok=True)
    commands = []
    for name in args.inputs:
        path = INPUTS / (name + ".txt")
        commands += expand((path if path.is_file() else Path(name)).read_text().splitlines())
    subprocess.run([str(program), str(args.address_map), str(args.reference), str(args.rom),
                    str(args.work)], input="\n".join(commands) + "\n", text=True, check=True)
    access = (args.work / "access.A.bin").read_bytes()
    ran, total, tables = coverage(
        access, json.loads((ROOT / "config/completed-build.json").read_text()),
        json.loads((ROOT / "config/shiftable-code-pointers.json").read_text()))
    print(f"functions run: {ran} of {total}; resource code pointers read: "
          f"{sum(t[1] for t in tables)} of {sum(t[2] for t in tables)}")
    if args.coverage:
        for name, read, size in tables:
            print(f"  {read:4} of {size:4}  {name}")


if __name__ == "__main__":
    main()
