#!/usr/bin/env python3
"""Classify the instruction differences that tools/quick_match.py saved (diagnostic only).

Reads WORK/ab.json (original and generated disassembly) and counts aligned
differences as register-only, stack-slot-only, branch-target-only, both
register and slot, other opcode/operand changes, and inserted/deleted
instructions. Register and slot counts usually point at allocation or
pseudo-numbering residues; insertions point at structure.

    python3 tools/classify_asm_diff.py build/quick-match/ab.json
"""
import collections
import difflib
import json
import re
import sys


def classify(a, b):
    def regs(s): return re.sub(r'\b(r\d+|sl|fp|ip|lr|sb)\b', 'R', s)
    def slots(s): return re.sub(r'\[sp, #\d+\]|sp, #\d+', 'SP', s)
    def targets(s): return re.sub(r'0x[0-9a-f]+', 'ADDR', s)
    counts = collections.Counter()
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if tag == 'equal':
            continue
        if tag == 'replace' and i2 - i1 == j2 - j1:
            for x, y in zip(a[i1:i2], b[j1:j2]):
                if targets(x) == targets(y):
                    counts['branch_target'] += 1
                elif slots(x) == slots(y):
                    counts['stack_slot'] += 1
                elif regs(x) == regs(y):
                    counts['register'] += 1
                elif regs(slots(x)) == regs(slots(y)):
                    counts['register_and_slot'] += 1
                else:
                    counts['opcode'] += 1
        else:
            counts['inserted_or_deleted'] += max(i2 - i1, j2 - j1)
    return counts


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    data = json.load(open(sys.argv[1]))
    print(json.dumps(dict(classify(data['A'], data['B']))), 'original_instructions', len(data['A']))


if __name__ == '__main__':
    main()
