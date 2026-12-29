#!/usr/bin/env python3
"""Score textual source variants of one candidate with tools/quick_match.py (diagnostic only).

VARIANTS.py defines VARIANTS = [(name, [(old, new), ...]), ...]; each
variant applies its replacements to BASE.c (every `old` must occur) and is
compiled and compared at ADDR/SIZE. Prints one line per variant: EXACT (the
variant is also written to WORK/EXACT_<name>.c) or the generated size and
score. Use it to close an equivalence class of spellings quickly; a variant
that matches must still be made readable and pass the normal gates.

    python3 tools/source_variants.py --rom "$RETAIL_ROM" base.c 0x080154D8 720 variants.py [quick_match options]
"""
import argparse
import re
import runpy
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--rom', required=True)
    parser.add_argument('base')
    parser.add_argument('address')
    parser.add_argument('size')
    parser.add_argument('variants')
    parser.add_argument('--work', default=str(ROOT / 'build/source-variants'))
    args, extra = parser.parse_known_args()
    work = Path(args.work)
    work.mkdir(parents=True, exist_ok=True)
    text = Path(args.base).read_text()
    for name, replacements in runpy.run_path(args.variants)['VARIANTS']:
        variant = text
        missing = [old for old, _ in replacements if old not in variant]
        if missing:
            print(name, 'MISSING', missing[0][:60].replace('\n', ' '))
            continue
        for old, new in replacements:
            variant = variant.replace(old, new)
        path = work / f'{name}.c'
        path.write_text(variant)
        out = subprocess.run([sys.executable, str(ROOT / 'tools/quick_match.py'), '--rom', args.rom, '-q',
                              str(path), args.address, args.size, '--work', str(work / 'qm'), *extra],
                             capture_output=True, text=True)
        output = out.stdout + out.stderr
        if 'EXACT' in output:
            (work / f'EXACT_{name}.c').write_text(variant)
            print(name, 'EXACT')
            continue
        match = re.search(r'gen (\d+).*\n.*SCORE (\d+)', output)
        print(name, 'gen %s score %s' % match.groups() if match else output.strip().splitlines()[-1][:120])


if __name__ == '__main__':
    main()
