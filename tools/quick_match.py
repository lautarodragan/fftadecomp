#!/usr/bin/env python3
"""Fast local compile-and-compare loop for one C candidate (diagnostic only).

Preprocesses SRC with the repository includes, compiles it with the pinned
agbcc `-O2 -mthumb-interwork`, links it at ADDR against
asm/external_thumb_symbols.s (omitting symbols the candidate defines), any
--sup supplements, and automatic bindings for undefined names that end in an
address (`func_08012345` as Thumb code, `data_0201F4F0`/`g_..._0201F4F0` as
data), then compares the first SIZE bytes with the private retail ROM.

Prints `EXACT` or an instruction-level diff and a SCORE (number of differing
instructions). The disassembly of both sides is saved as WORK/ab.json for
tools/classify_asm_diff.py. This never edits the selection and is no
substitute for tools/build_function.py or the integrated build.

    python3 tools/quick_match.py --rom "$RETAIL_ROM" build/work/candidate.c 0x080154D8 720
"""
import argparse
import difflib
import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x08000000
AS = ['arm-none-eabi-as', '-mcpu=arm7tdmi', '-mthumb-interwork']


def run(argv):
    result = subprocess.run(argv, capture_output=True, text=True)
    if result.returncode:
        sys.stdout.write(' '.join(map(str, argv)) + '\n' + result.stdout + result.stderr)
        sys.exit(1)
    return result.stdout


def defined_symbols(obj):
    return [l.split()[-1] for l in run(['arm-none-eabi-nm', obj]).splitlines() if len(l.split()) == 3]


def disassemble(path, address):
    out = run(['arm-none-eabi-objdump', '-D', '-b', 'binary', '-marm', '-Mforce-thumb',
               f'--adjust-vma={hex(address)}', str(path)])
    lines = []
    for line in out.splitlines():
        if ':\t' in line and line.strip()[0] in '0123456789abcdef':
            parts = line.split('\t')
            lines.append(' '.join(parts[2:]).split('@')[0].strip() if len(parts) > 2 else line)
    return lines


def check_work_dir(work):
    """Refuse a work directory that git would track: it receives retail bytes (o.bin)."""
    resolved = work.resolve()
    try:
        resolved.relative_to(ROOT)
    except ValueError:
        return
    probe = resolved / 'ab.json'  # disassembly of retail code; *.bin is ignored globally
    ignored = subprocess.run(['git', '-C', str(ROOT), 'check-ignore', '-q', str(probe)],
                             capture_output=True).returncode == 0
    if not ignored:
        sys.exit(f'quick_match: refusing --work {work}: it is inside the repository and not git-ignored, '
                 'and the work directory receives retail ROM bytes and disassembly (o.bin, ab.json). Use a path outside the '
                 'checkout (e.g. a scratch directory) or under build/.')


def compare(args):
    address = int(args.address, 16)
    work = Path(args.work)
    check_work_dir(work)
    work.mkdir(parents=True, exist_ok=True)
    includes = ['-I', str(ROOT / 'include')] + sum((['-I', i] for i in args.include), [])
    run(['clang', '-E', '-P', '-x', 'c', '-nostdinc', *includes, *['-D' + d for d in args.define],
         args.source, '-o', str(work / 't.i')])
    run([str(ROOT / 'build/toolchain' / args.compiler), '-O2', '-mthumb-interwork', *args.cflag, str(work / 't.i'),
         '-o', str(work / 't.s')])
    run([*AS, str(work / 't.s'), '-o', str(work / 't.o')])
    objs = [str(work / 't.o')]
    omit = sum((['--defsym', 'OMIT_' + name + '=1'] for name in defined_symbols(work / 't.o')), [])
    if not args.no_external_symbols:
        run([*AS, *omit, str(ROOT / 'asm/external_thumb_symbols.s'), '-o', str(work / 'ext.o')])
        objs.append(str(work / 'ext.o'))
    for i, sup in enumerate(args.sup):
        run([*AS, sup, '-o', str(work / f'sup{i}.o')])
        objs.append(str(work / f'sup{i}.o'))
    symbol_map = json.loads(Path(args.symbol_map).read_text()) if args.symbol_map else {}
    undefined = set(re.findall(r'^\s+U (\S+)$', run(['arm-none-eabi-nm', str(work / 't.o')]), re.M))
    defined = set()
    for obj in objs[1:]:
        defined |= set(defined_symbols(obj))
    auto = []
    for name in sorted(undefined - defined):
        match = re.search(r'_([0-9A-Fa-f]{8})$', name)
        if match:
            value = int(match.group(1), 16)
            if name.startswith('func_') and value < 0x0A000000:
                auto.append(f'.global {name}\n.thumb_set {name}, {hex(value | 1)}\n')
            else:
                auto.append(f'.global {name}\n.set {name}, {hex(value)}\n')
        elif name in symbol_map:
            kind, value = symbol_map[name]
            auto.append(f'.global {name}\n.{kind} {name}, {hex(value)}\n')
        else:
            print('UNRESOLVED', name)
    if auto:
        (work / 'auto.s').write_text('.syntax unified\n.thumb\n' + ''.join(auto))
        run([*AS, str(work / 'auto.s'), '-o', str(work / 'auto.o')])
        objs.append(str(work / 'auto.o'))
        if not args.quiet:
            print('auto-bound:', ' '.join(a.split()[1] for a in auto))
    elif (work / 'auto.s').exists():
        os.unlink(work / 'auto.s')
    link = subprocess.run(['arm-none-eabi-ld', '-T', str(ROOT / 'config/symbols.ld'), '-Ttext', hex(args.link_address if args.link_address is not None else address),
                           *objs, '-o', str(work / 't.elf')], capture_output=True, text=True)
    if link.returncode:
        print(link.stderr[:3000])
        sys.exit(1)
    run(['arm-none-eabi-objcopy', '-O', 'binary', '-j', '.text', str(work / 't.elf'), str(work / 't.bin')])
    generated = (work / 't.bin').read_bytes()
    if args.trailing:
        generated = generated[:-args.trailing]
    rom = Path(args.rom).read_bytes()
    original = rom[address - BASE:address - BASE + args.size]
    exact = generated[:args.size] == original and (
        len(generated) == args.size or (len(generated) - args.size < 4 and not any(generated[args.size:])))
    print('gen', len(generated), 'orig', args.size, 'EXACT' if exact else 'DIFF',
          'extra=%d' % (len(generated) - args.size))
    if exact:
        return 0
    (work / 'o.bin').write_bytes(original)
    shown = args.link_address if args.link_address is not None else address
    a = disassemble(work / 'o.bin', shown)
    b = disassemble(work / 't.bin', shown)
    (work / 'ab.json').write_text(json.dumps({'A': a, 'B': b}))
    matcher = difflib.SequenceMatcher(None, a, b, autojunk=False)
    print('SCORE', sum(max(i2 - i1, j2 - j1) for tag, i1, i2, j1, j2 in matcher.get_opcodes() if tag != 'equal'))
    if not args.quiet:
        for n, line in enumerate(difflib.unified_diff(a, b, 'orig', 'gen', n=2, lineterm='')):
            if n > args.max_lines:
                break
            print(line)
    return 2


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--rom', required=True, help='private retail ROM')
    parser.add_argument('source')
    parser.add_argument('address', help='original entry address, e.g. 0x080154D8')
    parser.add_argument('size', type=lambda v: int(v, 0), help='original range size in bytes')
    parser.add_argument('--sup', action='append', default=[], help='symbol supplement (.s), repeatable')
    parser.add_argument('--include', action='append', default=[], help='extra include directory')
    parser.add_argument('-D', dest='define', action='append', default=[])
    parser.add_argument('--symbol-map', help='optional JSON {name: ["thumb_set"|"set", address]}')
    parser.add_argument('--link-address', type=lambda v: int(v, 0), default=None,
                        help="link .text here instead of at ADDRESS (a module's link_address)")
    parser.add_argument('--no-external-symbols', action='store_true',
                        help='do not link asm/external_thumb_symbols.s (modules with external_symbols: false)')
    parser.add_argument('--trailing', type=int, default=0, help='drop this many generated alignment bytes')
    parser.add_argument('--work', default=str(ROOT / 'build/quick-match'))
    parser.add_argument('--compiler', default='agbcc', choices=['agbcc', 'old_agbcc', 'agbcc_diag'],
                        help='old_agbcc only for library modules with a recorded profile; '
                             'agbcc_diag (tools/agbcc_diag) only for diagnosis, never for a match claim')
    parser.add_argument('--cflag', action='append', default=[],
                        help='extra compiler flag, only to check a recorded library profile')
    parser.add_argument('--max-lines', type=int, default=200)
    parser.add_argument('-q', '--quiet', action='store_true')
    sys.exit(compare(parser.parse_args()))


if __name__ == '__main__':
    main()
