#!/usr/bin/env python3
"""Scan one near miss for a single-input residual (diagnostic only).

Compiles a C candidate with the diagnostic agbcc (tools/agbcc_diag, built
by `python3 tools/agbcc_diag/build.py`) many times, each time forcing one
compiler input through an environment switch, and scores every variant with
tools/quick_match.py. A variant that scores much better than the natural
build says which input the original differs in; the source still has to be
changed so that the *pinned* compiler reproduces it (patterns.md, "Global
allocation priority" and the GCSE hash-table rows). Never a match claim.

Two scans:

* ``gcse``: forces GCSE's expression hash-table size (normally
  ``insns / 2 | 1``) to every odd size within ``--frac`` of the natural one.
  When some sizes score better, the residual is GCSE's pseudo order (PRE
  copies, late spill-slot order) and the insn count at GCSE is the lever.
* ``prio``: for every pseudo in the ``.lreg`` dump, doubles its live length
  (LA_DBL) and doubles / halves its weighted refs (LA_REFS), one at a time.
  A pseudo whose shift fixes many lines is the allocation-priority rival.

Candidates are named by source, address and size, or by address alone for a
WIP entry of undone/index.json (its primary source and listed alternatives,
with their quick_match arguments).

    python3 tools/diag_scan.py --rom "$RETAIL_ROM" gcse --wip 0x08134B88
    python3 tools/diag_scan.py --rom "$RETAIL_ROM" prio undone/0807A094.c 0x0807A094 1592
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from collections import Counter
from multiprocessing import Pool
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DIAG = ROOT / 'build/toolchain/agbcc_diag'


def score(job):
    rom, source, address, size, extra, env, work = job
    environment = dict(os.environ, **env)
    out = subprocess.run([sys.executable, str(ROOT / 'tools/quick_match.py'), '--rom', rom, '--compiler', 'agbcc_diag',
                          '--work', work, '-q', source, address, str(size), *extra],
                         capture_output=True, text=True, cwd=ROOT, env=environment)
    shutil.rmtree(work, ignore_errors=True)
    text = out.stdout + out.stderr
    if 'EXACT' in text:
        return 0
    match = re.search(r'SCORE (\d+)', text)
    return int(match.group(1)) if match else -1


def preprocess(source, work):
    path = Path(work) / 't.i'
    subprocess.run(['clang', '-E', '-P', '-x', 'c', '-nostdinc', '-I', str(ROOT / 'include'), str(ROOT / source),
                    '-o', str(path)], check=True)
    return path


def natural_table_size(source, work):
    unit = preprocess(source, work)
    out = subprocess.run([str(DIAG), '-O2', '-mthumb-interwork', str(unit), '-o', str(Path(work) / 't.s')],
                         capture_output=True, text=True, env=dict(os.environ, GCSE_HLOG='1'))
    sizes = [(int(h), int(n)) for h, n in re.findall(r'HSIZE (\d+) cuid (\d+)', out.stderr)]
    return max(sizes) if sizes else None


def pseudo_stats(source, work):
    unit = preprocess(source, work)
    subprocess.run([str(DIAG), '-O2', '-mthumb-interwork', '-dl', str(unit), '-o', str(Path(work) / 't.s')],
                   capture_output=True, cwd=work, check=True)
    stats = {}
    for line in (Path(work) / 't.i.lreg').read_text().splitlines():
        match = re.match(r'Register (\d+) used (\d+) times across (\d+) insns', line)
        if match:
            stats[int(match.group(1))] = (int(match.group(2)), int(match.group(3)))
    return stats


def candidates(args):
    if not args.wip:
        return [(args.target[0], args.target[1], int(args.target[2]), args.target[3:] + args.extra)]
    index = json.loads((ROOT / 'undone/index.json').read_text())
    rows = []
    for entry in index['candidates']:
        if entry['address'] not in args.target or entry.get('no_candidate'):
            continue
        variants = [(entry['source'], entry.get('quick_match_args', []))]
        variants += [(alt['source'], alt.get('quick_match_args', [])) for alt in entry.get('alternatives', [])]
        rows += [(source, entry['address'], entry['original_bytes'], extra) for source, extra in variants]
    return rows


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--rom', required=True)
    parser.add_argument('--jobs', type=int, default=4)
    parser.add_argument('--frac', type=float, default=0.4, help='gcse: scanned share around the natural size')
    parser.add_argument('--wip', action='store_true', help='targets are addresses of undone/index.json entries')
    parser.add_argument('--show', type=int, default=8)
    parser.add_argument('scan', choices=['gcse', 'prio'])
    parser.add_argument('target', nargs='+', help='SOURCE ADDRESS SIZE [quick_match args such as --sup FILE], '
                        'or addresses with --wip')
    args, args.extra = parser.parse_known_args()
    if not DIAG.exists():
        sys.exit(f'{DIAG} is missing: run python3 tools/agbcc_diag/build.py')
    with tempfile.TemporaryDirectory(prefix='diag-scan-') as tmp, Pool(args.jobs) as pool:
        for source, address, size, extra in candidates(args):
            work = Path(tmp) / address
            work.mkdir(exist_ok=True)
            base = score((args.rom, source, address, size, extra, {}, str(work / 'base')))
            if base < 0:
                print(f'{address} {source}: does not compile or link')
                continue
            if args.scan == 'gcse':
                natural = natural_table_size(source, work)
                if not natural:
                    print(f'{address} {source}: base {base}, no GCSE pass')
                    continue
                hsize = natural[0]
                low = max(11, int(hsize * (1 - args.frac))) | 1
                sizes = list(range(low, int(hsize * (1 + args.frac)) + 1, 2))
                jobs = [(args.rom, source, address, size, extra, {'GCSE_HSIZE': str(h)}, str(work / f'h{h}'))
                        for h in sizes]
                results = list(zip(sizes, pool.map(score, jobs)))
                valid = [r for _, r in results if r >= 0]
                best = min(valid) if valid else -1
                hits = [h for h, r in results if r == best]
                spread = sorted(Counter(r for _, r in results).items())[:6]
                print(f'{address} {source}: base {base}, table {hsize} ({natural[1]} insns); '
                      f'best {best} at {len(hits)}/{len(sizes)} sizes {hits[:args.show]}; scores {spread}')
            else:
                stats = pseudo_stats(source, work)
                jobs, labels = [], []
                for regno, (refs, length) in sorted(stats.items()):
                    for env in ({'LA_DBL': str(regno)}, {'LA_REFS': f'{regno}:{refs * 2}'},
                                {'LA_REFS': f'{regno}:{max(1, refs // 2)}'}):
                        jobs.append((args.rom, source, address, size, extra, env, str(work / f'p{len(jobs)}')))
                        labels.append(' '.join(f'{k}={v}' for k, v in env.items()) + f' (refs {refs}, live {length})')
                results = sorted((r, label) for r, label in zip(pool.map(score, jobs), labels) if r >= 0)
                print(f'{address} {source}: base {base}, {len(stats)} pseudos; best:')
                for r, label in results[:args.show]:
                    print(f'  {r:5d}  {label}')


if __name__ == '__main__':
    main()
