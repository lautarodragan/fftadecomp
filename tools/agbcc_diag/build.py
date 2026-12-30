#!/usr/bin/env python3
"""Build build/toolchain/agbcc_diag: the pinned agbcc plus diagnostic switches.

Diagnostics only (tools/regalloc_explain.py, tools/diag_scan.py). Two patches:

* qty-dump.patch adds one block to local-alloc.c's block_alloc that, when the
  environment variable AGBCC_QTY_DUMP names a file, appends one line per
  quantity with the inputs of its allocation priority and the hard register
  chosen.
* env-switches.patch adds environment switches that force one allocator or
  GCSE input: GCSE_HSIZE=<n> (GCSE expression hash-table size; GCSE_HLOG=1
  prints the natural size and insn count), LA_REFS=<regno>:<n> and
  LA_LEN=<regno>:<n> (a pseudo's weighted refs / live length after
  update_equiv_regs), LA_DBL=<regno> (double a live length), LA_NODBL=<regno>
  (skip update_equiv_regs' doubling; LA_DBLLOG=1 logs it) and CSE_SWAPLOG=1
  (log CSE's equivalence-order and copy-swap decisions).

With no switch set it does not change code generation; regalloc_explain.py
checks that the diagnostic compiler's output equals the pinned compiler's for
every unit it analyses. Never use this binary for a selected module or a
match claim.
"""
import shutil
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def main():
    source = ROOT / 'vendor/agbcc/gcc'
    dest = ROOT / 'build/toolchain'
    work = dest / 'agbcc_diag-work'
    if work.exists():
        shutil.rmtree(work)
    shutil.copytree(source, work)
    for patch in ('qty-dump.patch', 'env-switches.patch'):
        subprocess.run(['patch', '-p1', '-i', str(Path(__file__).with_name(patch))], cwd=work, check=True)
    with (dest / 'bootstrap-agbcc_diag.log').open('w') as log:
        # Upstream generated-header dependencies require a serial build.
        subprocess.run(['make', '-C', str(work), '-j1', 'CC=clang'], stdout=log, stderr=subprocess.STDOUT, check=True)
    shutil.copy2(work / 'agbcc', dest / 'agbcc_diag')
    shutil.rmtree(work)
    print('Built', dest / 'agbcc_diag')


if __name__ == '__main__':
    main()
