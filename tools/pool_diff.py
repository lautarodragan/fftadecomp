#!/usr/bin/env python3
"""Compare the data an original and a candidate function refer to (diagnostic only).

A near miss can hide a semantic bug behind what looks like a layout diff: a
wrong struct field, constant or callee (lane 39's 0x0806D664 read
controller + 0x1508 where the original reads controller + 0xB54). This tool
reads the quick_match work directory (o.bin = original, t.bin = candidate,
both placed at ADDR) and reports, independently of code size and register
choice:

* constants: every literal-pool word, plus values derived from a known
  constant in straight-line code (`ldr r3, =0x2d48; subs r3, #144` also
  yields 0x2cb8), so a different reload or rematerialization does not show
  up; words that point into the function (jump tables, local code) are
  left out, and so are constants added to sp (frame offsets);
* calls: `bl` targets outside the function;
* fields: (opcode, immediate offset) of memory accesses whose base is not
  sp or pc (small struct offsets);
* immediates: movs/cmp immediates.

Each kind is reported as the values only one side has (a wrong field,
constant or callee shows up here, whatever the layout); `--counts` adds the
values both sides use a different number of times (usually cse, reload or
cross-jumping, rarely a bug).

Usage:

    python3 tools/quick_match.py --rom ROM SRC ADDR SIZE --work W -q
    python3 tools/pool_diff.py W ADDR

Nothing here edits the selection, and no retail bytes are printed beyond
the words and immediates being compared.
"""

import argparse
import collections
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

PC_LOAD = re.compile(r'^ldr\s+(\w+), \[pc, #(\d+)\]')
MEM = re.compile(r'^(ldr|str)(b|h|sb|sh)?\s+(\w+), \[(\w+), #(-?\d+)\]')
CALL = re.compile(r'^bl\s+0x([0-9a-f]+)')
BRANCH = re.compile(r'^b(?:eq|ne|cs|cc|hs|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)?(?:\.n|\.w)?\s+0x([0-9a-f]+)')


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


def analyse(data, address):
    """Instruction stream with data removed and pc loads resolved.

    Returns a dict: `stream` [(address, text)] where a literal load reads
    `ldr rX, =0xVALUE`; `constants` every word loaded from the pool plus every
    value derived from a known constant by adds/subs/lsls/negs/mvns in
    straight-line code (so `ldr r3, =0x2d48; subs r3, #144` also yields
    0x2cb8); `calls` the absolute `bl` targets; `fields` the (opcode,
    immediate offset) of every memory access whose base is not sp or pc;
    `immediates` the immediate operand of every movs/cmp.
    """
    end = address + len(data)
    insns = objdump(data, address)

    def word(at):
        off = at - address
        if 0 <= off and off + 4 <= len(data):
            return struct.unpack_from('<I', data, off)[0]
        return None

    data_addrs = set()
    loads = {}
    for at, text in insns:
        m = PC_LOAD.match(text)
        if m and at not in data_addrs:
            target = ((at + 4) & ~3) + int(m.group(2))
            value = word(target)
            if value is None:
                continue
            loads[at] = (m.group(1), value)
            data_addrs.update((target, target + 2))
            # A jump table: the loaded word points into the function and the
            # words there are function addresses.
            if address <= value < end and value % 4 == 0:
                t = value
                while True:
                    w = word(t)
                    if w is None or not (address <= w < end + 0x200):
                        break
                    data_addrs.update((t, t + 2))
                    t += 4
    stream = []
    for at, text in insns:
        if at in data_addrs:
            continue
        if at in loads:
            reg, value = loads[at]
            text = f'ldr {reg}, =0x{value:08x}'
        stream.append((at, text))
    targets = {int(m.group(1), 16) for _, t in stream for m in [BRANCH.match(t)] if m}
    out = {'stream': stream, 'constants': [], 'calls': [], 'fields': [], 'immediates': []}
    known = {}
    produced = {}  # register -> index in constants of the value it holds
    constants, frame = [], set()
    for at, text in stream:
        if at in targets:
            known.clear()
            produced.clear()
        m = CALL.match(text)
        if m:
            out['calls'].append(int(m.group(1), 16))
            known.clear()
            produced.clear()
            continue
        if BRANCH.match(text) or text.startswith(('bx', 'pop', 'push')):
            known.clear()
            produced.clear()
            continue
        m = MEM.match(text)
        if m and m.group(4) not in ('sp', 'pc'):
            out['fields'].append((m.group(1) + (m.group(2) or ''), int(m.group(5))))
        m = re.match(r'^(movs|cmp)\s+(\w+), #(-?\d+)$', text)
        if m:
            out['immediates'].append((m.group(1), int(m.group(3))))
        # A constant added to sp is a frame offset, not data: drop it.
        m = re.match(r'^add\s+(?:(\w+), sp|sp, (\w+))$', text)
        if m and (m.group(1) or m.group(2)) in produced:
            frame.add(produced.pop(m.group(1) or m.group(2)))
        value = derive(text, known)
        ops = re.split(r'[\s,]+', text)
        dest = ops[1] if len(ops) > 1 else None
        writes = dest and not text.startswith(('str', 'cmp', 'cmn', 'tst'))
        if writes:
            known.pop(dest, None)
            produced.pop(dest, None)
        if value is not None and dest:
            value &= 0xffffffff
            known[dest] = value
            if text.startswith('ldr') or value >= 0x100:
                produced[dest] = len(constants)
                constants.append(value)
    out['constants'] = [v for i, v in enumerate(constants) if i not in frame]
    return out


def derive(text, known):
    """Value written by `text` if it is a constant (or a constant of `known`)."""
    m = re.match(r'^ldr\s+(\w+), =0x([0-9a-f]+)$', text)
    if m:
        return int(m.group(2), 16)
    m = re.match(r'^movs\s+(\w+), #(\d+)$', text)
    if m:
        return int(m.group(2))
    m = re.match(r'^(adds|subs|lsls|lsrs|asrs)\s+(\w+), (?:(\w+), )?#(\d+)$', text)
    if m:
        src = m.group(3) or m.group(2)
        if src in known:
            v, k = known[src], int(m.group(4))
            return {'adds': v + k, 'subs': v - k, 'lsls': v << k, 'lsrs': v >> k,
                    'asrs': (v - (1 << 32) if v & 0x80000000 else v) >> k}[m.group(1)]
    m = re.match(r'^(negs|mvns)\s+(\w+), (\w+)$', text)
    if m and m.group(3) in known:
        v = known[m.group(3)]
        return -v if m.group(1) == 'negs' else ~v
    return None


def local(value, address, end):
    v = value & ~1
    return address <= v < end + 0x200


def differences(a, b, keep=lambda v: True):
    """(only in a, only in b) as sets, then the multiset count differences."""
    ca = collections.Counter(v for v in a if keep(v))
    cb = collections.Counter(v for v in b if keep(v))
    only_a = sorted(set(ca) - set(cb))
    only_b = sorted(set(cb) - set(ca))
    counts = sorted((v, ca[v], cb[v]) for v in set(ca) & set(cb) if ca[v] != cb[v])
    return only_a, only_b, counts


def compare(orig, cand, address):
    end = address + max(len(orig), len(cand))
    a = analyse(orig, address)
    b = analyse(cand, address)
    nonlocal_ = lambda v: not local(v, address, end)
    return {
        'constants': differences(a['constants'], b['constants'], nonlocal_),
        'calls': differences(a['calls'], b['calls'], nonlocal_),
        'fields': differences(a['fields'], b['fields']),
        'immediates': differences(a['immediates'], b['immediates']),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('work', help='quick_match work directory holding o.bin and t.bin')
    parser.add_argument('address', type=lambda v: int(v, 0))
    parser.add_argument('--counts', action='store_true', help='also print values both sides use a different number of times')
    args = parser.parse_args()
    work = Path(args.work)
    r = compare((work / 'o.bin').read_bytes(), (work / 't.bin').read_bytes(), args.address)
    fmt = {
        'constants': lambda v: f'0x{v:08x}',
        'calls': lambda v: f'0x{v:08x}',
        'fields': lambda v: f'{v[0]}#{v[1]}',
        'immediates': lambda v: f'{v[0]}#{v[1]}',
    }
    for kind in ('constants', 'calls', 'fields', 'immediates'):
        only_a, only_b, counts = r[kind]
        f = fmt[kind]
        print(f'{kind:10} only original:  ' + (' '.join(map(f, only_a)) or '-'))
        print(f'{kind:10} only candidate: ' + (' '.join(map(f, only_b)) or '-'))
        if args.counts and counts:
            print(f'{kind:10} counts (orig/cand): ' + ' '.join(f'{f(v)}:{x}/{y}' for v, x, y in counts))
    return 0


if __name__ == '__main__':
    sys.exit(main())
