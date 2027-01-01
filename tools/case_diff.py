#!/usr/bin/env python3
"""Per-case diff of a switch-dispatched function (diagnostic only).

A large state machine (one `switch` over a selector, compiled to a jump
table) is easier to work on case by case: SCORE mixes every case, and one
case's size change shifts the addresses of all the later ones. This tool
reads a quick_match work directory (o.bin = original, t.bin = candidate,
both placed at ADDR), finds the jump table in each side independently (the
`ldr rX, [pc, #n]` of the table address in front of the `mov pc, rY`; the
table is the run of words there that point into the function), splits both
functions into the code before the table (case -1: prologue and dispatch)
and one block per case (from its target to the next distinct target), and
compares each case's normalized instructions (pool offsets and absolute
addresses masked) with difflib.

Usage:

    python3 tools/quick_match.py --rom ROM SRC ADDR SIZE --work W -q
    python3 tools/case_diff.py W ADDR                 # one line per case
    python3 tools/case_diff.py W ADDR --show 9        # that case side by side
    python3 tools/case_diff.py W ADDR --table 2       # the function's 2nd table

`off` counts the instructions of the non-equal opcodes (the larger side of
each replace, insert or delete). Cases sharing a target are compared once
(the first case listed) and marked `=N`. Nothing here edits the selection;
only the two work-directory images are read.
"""

import argparse
import difflib
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

PC_LOAD = re.compile(r'^ldr\s+(\w+), \[pc, #(\d+)\]')
MOV_PC = re.compile(r'^mov\s+pc, (\w+)')


def objdump(data, address):
    """Return [(address, text)] decoded as Thumb, one entry per instruction."""
    with tempfile.NamedTemporaryFile(suffix='.bin') as tmp:
        tmp.write(data)
        tmp.flush()
        proc = subprocess.run(['arm-none-eabi-objdump', '-D', '-b', 'binary', '-marm', '-Mforce-thumb',
                               f'--adjust-vma={hex(address)}', tmp.name], capture_output=True, check=True)
    out = []
    for line in proc.stdout.decode().splitlines():
        m = re.match(r'^\s*([0-9a-f]+):\t([0-9a-f ]+)\t(.*)$', line)
        if m:
            out.append((int(m.group(1), 16), m.group(3).split('@')[0].strip()))
    return out


def normalize(text):
    """Mask what moves with layout: pool offsets and absolute addresses."""
    text = re.sub(r'\s+', ' ', text)
    text = re.sub(r'\[pc, #\d+\]', '[pc]', text)
    text = re.sub(r'0x[0-9a-f]{7,8}', 'ADDR', text)
    return text


def find_tables(data, address, insns):
    """Every jump table: [(table address, [targets])] in code order."""
    end = address + len(data)

    def word(at):
        off = at - address
        if 0 <= off and off + 4 <= len(data):
            return struct.unpack_from('<I', data, off)[0]
        return None

    tables = []
    for i, (at, text) in enumerate(insns):
        m = MOV_PC.match(text)
        if not m:
            continue
        for j in range(i - 1, max(i - 6, -1), -1):
            lm = PC_LOAD.match(insns[j][1])
            if not lm:
                continue
            table = word(((insns[j][0] + 4) & ~3) + int(lm.group(2)))
            if table is None or not (address <= table < end):
                continue
            targets = []
            t = table
            while True:
                w = word(t)
                if w is None or w & 1 or not (address <= w < end):
                    break
                targets.append(w)
                t += 4
            if targets:
                tables.append((table, targets))
            break
    return tables


def split_cases(data, address, table_index=1):
    """Return (blocks, table) where blocks maps case -> (start, end, [normalized])."""
    insns = objdump(data, address)
    tables = find_tables(data, address, insns)
    if len(tables) < table_index:
        raise SystemExit(f'jump table {table_index} not found ({len(tables)} found)')
    table, targets = tables[table_index - 1]
    end = address + len(data)
    starts = sorted(set(targets))
    blocks = {-1: (address, table + 4 * len(targets),
                   [normalize(t) for a, t in insns if address <= a < table])}
    for case, start in enumerate(targets):
        later = [s for s in starts if s > start]
        stop = later[0] if later else end
        blocks[case] = (start, stop, [normalize(t) for a, t in insns if start <= a < stop])
    return blocks, targets


def score(a, b):
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag != 'equal')


def side_by_side(a, b, context=2):
    """Lines of a compressed side-by-side view of two normalized sequences."""
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    rows = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        for k in range(max(i2 - i1, j2 - j1)):
            left = a[i1 + k] if i1 + k < i2 else ''
            right = b[j1 + k] if j1 + k < j2 else ''
            rows.append((tag != 'equal', left, right))
    shown = {j for i, r in enumerate(rows) if r[0] for j in range(i - context, i + context + 1)}
    out, last = [], -2
    for i, (differs, left, right) in enumerate(rows):
        if i not in shown:
            continue
        if i != last + 1:
            out.append('   ...')
        last = i
        out.append(f'{left[:40]:<40} {"|" if differs else " "} {right[:40]}')
    return out


def compare(original, candidate, address, table_index=1):
    """[(case, orig (start, len), cand (start, len), off, first case with the same target)]."""
    a, ta = split_cases(original, address, table_index)
    b, tb = split_cases(candidate, address, table_index)
    if len(ta) != len(tb):
        raise SystemExit(f'table sizes differ: {len(ta)} against {len(tb)}')
    first = {}
    rows = []
    for case in [-1] + list(range(len(ta))):
        same = None
        if case >= 0:
            same = first.setdefault(ta[case], case)
            if same == case:
                same = None
        oa, ob = a[case], b[case]
        off = 0 if same is not None else score(oa[2], ob[2])
        rows.append((case, (oa[0], oa[1] - oa[0]), (ob[0], ob[1] - ob[0]), off, same))
    return rows, a, b


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    parser.add_argument('work', type=Path, help='quick_match work directory (o.bin, t.bin)')
    parser.add_argument('address', type=lambda s: int(s, 0), help='function address')
    parser.add_argument('--table', type=int, default=1, help='which jump table (1 = first in code order)')
    parser.add_argument('--show', type=int, action='append', default=[], help='case to show side by side')
    parser.add_argument('--context', type=int, default=2)
    args = parser.parse_args(argv)
    original = (args.work / 'o.bin').read_bytes()
    candidate = (args.work / 't.bin').read_bytes()
    rows, a, b = compare(original, candidate, args.address, args.table)
    total = 0
    for case, (oa, ol), (ca, cl), off, same in rows:
        total += off
        note = f'  ={same}' if same is not None else ''
        print(f'case {case:3d}  orig {oa:#x} {ol:5d}  cand {ca:#x} {cl:5d}  off {off:4d}{note}')
    print(f'total {total}')
    for case in args.show:
        print(f'\n== case {case}')
        print('\n'.join(side_by_side(a[case][2], b[case][2], args.context)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
