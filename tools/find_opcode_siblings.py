#!/usr/bin/env python3
"""Rank selected modules by opcode-skeleton similarity to an original range.

Diagnostic only. For a target range of the private retail ROM, compares the
top five bits of every halfword (the Thumb opcode class) with each selected
module of similar size listed in src/completed-index.json, and prints the
closest ones. A high ratio suggests a sibling function whose source shape,
types and helper structure are worth starting from; it proves nothing about
the target's ABI or behaviour, and the result must still be matched exactly.

    python3 tools/find_opcode_siblings.py --rom "$RETAIL_ROM" 0x080154D8 720
"""
import argparse
import difflib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x08000000


def skeleton(rom, offset, size):
    data = rom[offset:offset + size]
    return [data[i + 1] >> 3 for i in range(0, len(data) - 1, 2)]


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--rom', required=True, type=Path, help='private retail ROM')
    parser.add_argument('address', help='target entry address, e.g. 0x080154D8')
    parser.add_argument('size', type=lambda v: int(v, 0), help='target range size in bytes')
    parser.add_argument('--limit', type=int, default=8)
    parser.add_argument('--min-ratio', type=float, default=0.25)
    args = parser.parse_args()
    rom = args.rom.read_bytes()
    offset = int(args.address, 16) - BASE
    target = skeleton(rom, offset, args.size)
    index = json.loads((ROOT / 'src/completed-index.json').read_text())
    results = []
    for row in index['modules']:
        size = row['original_bytes']
        if row['rom_offset'] == offset or not 0.6 * args.size <= size <= 1.6 * args.size:
            continue
        matcher = difflib.SequenceMatcher(None, target, skeleton(rom, row['rom_offset'], size),
                                          autojunk=False)
        if matcher.real_quick_ratio() < args.min_ratio or matcher.quick_ratio() < args.min_ratio:
            continue
        ratio = matcher.ratio()
        if ratio >= args.min_ratio:
            results.append((ratio, row['entry'], size, row['source']))
    for ratio, entry, size, source in sorted(results, reverse=True)[:args.limit]:
        print(f'{ratio:.3f} {entry} {size} {source}')


if __name__ == '__main__':
    main()
