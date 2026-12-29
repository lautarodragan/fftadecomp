#!/usr/bin/env python3
"""Rank selected modules by opcode-skeleton similarity to an original range.

Diagnostic only. For a target range of the private retail ROM, compares the
top five bits of every halfword (the Thumb opcode class) with each selected
module of similar size listed in src/completed-index.json, and prints the
closest ones. It also compares the sets of direct call targets (BL) and of
literal-pool words, and the multiset of load/store field offsets
(`[rN, #imm]`), which find siblings that share callees, globals or struct
layouts even when their control flow differs; `--sort` picks the ranking
(default: the mean of the four scores). A high score suggests a sibling
function whose source shape, types and helper structure are worth starting
from; it proves nothing about
the target's ABI or behaviour, and the result must still be matched exactly.

    python3 tools/find_opcode_siblings.py --rom "$RETAIL_ROM" 0x080154D8 720
"""
import argparse
import collections
import difflib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x08000000


def skeleton(rom, offset, size):
    data = rom[offset:offset + size]
    return [data[i + 1] >> 3 for i in range(0, len(data) - 1, 2)]


def features(rom, offset, size):
    """Direct call targets, literal words and load/store offsets of a range."""
    data = rom[offset:offset + size]
    calls, literals, offsets = set(), set(), collections.Counter()
    i = 0
    while i + 1 < len(data):
        h = data[i] | data[i + 1] << 8
        if h >> 11 == 0x1E and i + 3 < len(data) and (data[i + 2] | data[i + 3] << 8) >> 11 == 0x1F:
            low = data[i + 2] | data[i + 3] << 8
            disp = ((h & 0x7FF) << 12) | ((low & 0x7FF) << 1)
            if disp & 0x400000:
                disp -= 0x800000
            calls.add(BASE + offset + i + 4 + disp)
            i += 4
            continue
        if h >> 11 == 0x09:  # ldr rd, [pc, #imm]
            at = ((i + 4) & ~3) + (h & 0xFF) * 4
            if at + 4 <= len(data):
                literals.add(int.from_bytes(data[at:at + 4], 'little'))
        elif h >> 13 == 0x3:  # ldr/str/ldrb/strb rd, [rn, #imm5]
            offsets[((h >> 6) & 0x1F) << (0 if h & 0x1000 else 2)] += 1
        elif h >> 12 == 0x8:  # ldrh/strh rd, [rn, #imm5]
            offsets[((h >> 6) & 0x1F) << 1] += 1
        i += 2
    return calls, literals, offsets


def jaccard(a, b):
    return len(a & b) / len(a | b) if a or b else 0.0


def overlap(a, b):
    common = sum((a & b).values())
    total = sum((a | b).values())
    return common / total if total else 0.0


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--rom', required=True, type=Path, help='private retail ROM')
    parser.add_argument('address', help='target entry address, e.g. 0x080154D8')
    parser.add_argument('size', type=lambda v: int(v, 0), help='target range size in bytes')
    parser.add_argument('--limit', type=int, default=8)
    parser.add_argument('--min-ratio', type=float, default=0.25)
    parser.add_argument('--sort', choices=('mean', 'opcodes', 'calls', 'literals', 'offsets'), default='mean')
    args = parser.parse_args()
    rom = args.rom.read_bytes()
    offset = int(args.address, 16) - BASE
    target = skeleton(rom, offset, args.size)
    target_features = features(rom, offset, args.size)
    index = json.loads((ROOT / 'src/completed-index.json').read_text())
    results = []
    for row in index['modules']:
        size = row['original_bytes']
        if row['rom_offset'] == offset or not 0.4 * args.size <= size <= 2.5 * args.size:
            continue
        calls, literals, offsets = features(rom, row['rom_offset'], size)
        scores = {'calls': jaccard(target_features[0], calls),
                  'literals': jaccard(target_features[1], literals),
                  'offsets': overlap(target_features[2], offsets)}
        if 0.6 * args.size <= size <= 1.6 * args.size:
            matcher = difflib.SequenceMatcher(None, target, skeleton(rom, row['rom_offset'], size),
                                              autojunk=False)
            scores['opcodes'] = matcher.ratio() if matcher.quick_ratio() >= args.min_ratio else 0.0
        else:
            scores['opcodes'] = 0.0
        scores['mean'] = sum(scores.values()) / 4
        if scores[args.sort] >= args.min_ratio / 2:
            results.append((scores[args.sort], scores, row['entry'], size, row['source']))
    results.sort(key=lambda r: r[0], reverse=True)
    print('score opcodes calls literals offsets entry bytes source')
    for score, s, entry, size, source in results[:args.limit]:
        print(f"{score:.3f} {s['opcodes']:.2f} {s['calls']:.2f} {s['literals']:.2f} {s['offsets']:.2f} "
              f"{entry} {size} {source}")

if __name__ == '__main__':
    main()
