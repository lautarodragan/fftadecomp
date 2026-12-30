#!/usr/bin/env python3
"""Explain the register choices behind a near miss (diagnostic only).

For one C candidate this compiles the translation unit with a diagnostic
build of the pinned agbcc (tools/agbcc_diag: the pinned tree plus a
local-alloc dump; it is checked to emit the same bytes as the pinned
compiler), links it like tools/quick_match.py, aligns the analysed
function with the original and, for every instruction that differs only in
its registers, finds the pseudo-registers behind the differing operands
(through `-dp` insn numbers and the `.lreg`/`.greg` dumps).  For each pseudo
it prints the allocator's inputs and decision:

* local pseudos (one basic block, local-alloc.c): the quantity's refs,
  birth/death insn index, copy and plain register suggestions, its rank in
  the final allocation pass and the priority
  floor_log2(refs) * refs * size / (death - birth) * 10000;
* global pseudos (global.c): refs, live length, the priority
  floor_log2(refs) * refs * size / live_length * 10000 and the rank in
  "Registers to be allocated in sorted order";

then which pseudo holds the register the original uses there (the
competitor) and source-level changes that move the decision.

For block-local pseudos it also replays local-alloc (the "local-alloc
model" section): the final-pass order is rebuilt from the dumped
priorities, registers held by hard registers are inferred from the gaps
(below the register each quantity got, every register no earlier
overlapping quantity held), and every single move of one quantity to
another rank is simulated. It reports the move that gives the original's
register (and what else it changes), the refs or life that move needs, and
whether the quantity took a suggested register in the first pass or is a
tie of several pseudos instead; patterns.md "Local allocation" lists the
source shapes behind those cases.  refs are
weighted by loop depth (flow.c adds loop_depth for each use or set), ties go
to the lower quantity/allocno number, i.e. the pseudo created first.

It never edits the selection, and its suggestions are hypotheses to try
with tools/quick_match.py, not results.

    python3 tools/agbcc_diag/build.py            # once: build/toolchain/agbcc_diag
    python3 tools/regalloc_explain.py --rom "$RETAIL_ROM" undone/080198D4.c 0x080198D4 280
"""
import argparse
import collections
import difflib
import json
import math
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x08000000
AS = ['arm-none-eabi-as', '-mcpu=arm7tdmi', '-mthumb-interwork']
FIRST_PSEUDO = 17
REG_RE = re.compile(r'\b(r1[0-2]|r[0-9]|sl|fp|ip|sb|sp|lr|pc)\b')
REG_NUM = {**{f'r{i}': i for i in range(13)}, 'sb': 9, 'sl': 10, 'fp': 11, 'ip': 12, 'sp': 13, 'lr': 14, 'pc': 15}
HARD_NAME = {**{i: f'r{i}' for i in range(9)}, 9: 'sb', 10: 'sl', 11: 'fp', 12: 'ip', 13: 'sp', 14: 'lr', 15: 'pc'}


def run(argv, env=None, cwd=None):
    result = subprocess.run(argv, capture_output=True, text=True, env=env, cwd=cwd)
    if result.returncode:
        sys.exit(' '.join(map(str, argv)) + '\n' + result.stdout + result.stderr)
    return result.stdout


def floor_log2(n):
    return int(math.floor(math.log2(n))) if n > 0 else -1


def priority(refs, length, size=1):
    if length <= 0:
        return 0
    return int(floor_log2(refs) * refs * size / length * 10000)


def text_section(obj, out):
    run(['arm-none-eabi-objcopy', '-O', 'binary', '-j', '.text', str(obj), str(out)])
    return Path(out).read_bytes()


def disassemble(raw, address, work, name):
    path = work / name
    path.write_bytes(raw)
    out = run(['arm-none-eabi-objdump', '-D', '-b', 'binary', '-marm', '-Mforce-thumb',
               f'--adjust-vma={hex(address)}', str(path)])
    rows = []
    for line in out.splitlines():
        m = re.match(r'\s*([0-9a-f]+):\t(?:[0-9a-f]{4} ?)+\s*\t(.*)$', line)
        if m:
            rows.append((int(m.group(1), 16), m.group(2).split('@')[0].strip()))
    return rows


def normalize(text):
    text = re.sub(r'0x[0-9a-f]+', 'A', text)
    text = re.sub(r'\[pc, #\d+\]', '[pc]', text)
    return REG_RE.sub('R', text)


# ---------------------------------------------------------------- dumps

def split_functions(text):
    parts = {}
    for chunk in re.split(r'^;; Function ', text, flags=re.M)[1:]:
        name, _, body = chunk.partition('\n')
        parts[name.strip()] = parts.get(name.strip(), '') + body
    return parts


def parse_insns(body):
    """UID -> RTL text of each insn in a dump body."""
    insns = {}
    for m in re.finditer(r'^\((insn|jump_insn|call_insn) (\d+) .*?(?=^\((?:insn|jump_insn|call_insn|note|code_label|barrier) |\Z)',
                         body, flags=re.M | re.S):
        insns[int(m.group(2))] = m.group(0)
    return insns


def pseudos_in(rtl):
    return sorted({int(n) for n in re.findall(r'\(reg(?:/[a-z]+)*:\w+ (\d+)\)', rtl) if int(n) >= FIRST_PSEUDO})


def parse_reg_info(body):
    info = {}
    for m in re.finditer(r'^Register (\d+) used (\d+) times across (\d+) insns(.*)$', body, flags=re.M):
        rest = m.group(4)
        block = re.search(r'in block (\d+)', rest)
        calls = re.search(r'crosses (\d+) calls?', rest)
        info[int(m.group(1))] = {
            'refs': int(m.group(2)), 'live_length': int(m.group(3)),
            'block': int(block.group(1)) if block else None,
            'calls': int(calls.group(1)) if calls else 0,
            'user_var': 'user var' in rest, 'notes': rest.strip('; .')}
    return info


def parse_greg(body):
    order = [int(n) for n in re.findall(r'^Register (\d+), refs = \d+, live_length = -?\d+, size = \d+$', body, flags=re.M)]
    sizes = {int(a): (int(b), int(c), int(d)) for a, b, c, d in
             re.findall(r'^Register (\d+), refs = (\d+), live_length = (-?\d+), size = (\d+)$', body, flags=re.M)}
    to_alloc = re.search(r'^;; \d+ regs to allocate:(.*)$', body, flags=re.M)
    global_regs = [int(n) for n in re.findall(r'\d+', to_alloc.group(1))] if to_alloc else []
    conflicts = {int(a): [int(x) for x in b.split()] for a, b in re.findall(r'^;; (\d+) conflicts:(.*)$', body, flags=re.M)}
    disp = {}
    block = re.search(r';; Register dispositions:\n(.*?)\n\n', body, flags=re.S)
    if block:
        for a, b in re.findall(r'(\d+) in (\d+)', block.group(1)):
            disp[int(a)] = int(b)
    return {'order': order, 'stats': sizes, 'global': global_regs, 'conflicts': conflicts, 'disp': disp}


def parse_qty(path, function):
    rows = []
    if not path.exists():
        return rows
    for line in path.read_text().splitlines():
        f = line.split()
        if len(f) < 3 or f[0] != 'qty' or f[1] != function:
            continue
        kv = dict(x.split('=', 1) for x in f[2:])
        rows.append({'block': int(kv['block']), 'rank': int(kv['rank']), 'qty': int(kv['qty']),
                     'regs': [int(r) for r in kv['regs'].split(',') if r],
                     'refs': int(kv['refs']), 'birth': int(kv['birth']), 'death': int(kv['death']),
                     'size': int(kv['size']), 'calls': int(kv['calls']), 'sugg': int(kv['sugg']),
                     'copy_sugg': int(kv['copy_sugg']), 'phys': int(kv['phys']),
                     'copy_regs': [int(r) for r in kv['copy_regs'].split('.') if r],
                     'sugg_regs': [int(r) for r in kv['sugg_regs'].split('.') if r]})
    return rows


def listing_uids(lst):
    """Map .text offset -> (insn uid, asm text) from an `as -al` listing of a -dp compile."""
    result = {}
    section = '.text'
    for line in lst.splitlines():
        m = re.match(r'\s*\d+\s+([0-9a-f]{4}) ([0-9A-F]{4,8})\s+\t(.*)$', line)
        src = line.split('\t', 1)[-1] if '\t' in line else ''
        if re.search(r'^\s*\d+\s+\t?\s*\.(section|text|data)', line):
            section = '.text' if '.text' in line else 'other'
        if m and section == '.text':
            uid = re.search(r'@ (\d+)\t', m.group(3))
            result[int(m.group(1), 16)] = (int(uid.group(1)) if uid else None, m.group(3).split('@')[0].strip())
    return result


# ---------------------------------------------------------------- analysis

def explain(args):
    work = Path(args.work)
    work.mkdir(parents=True, exist_ok=True)
    diag_cc = Path(args.diag_compiler)
    if not diag_cc.is_file():
        sys.exit(f'{diag_cc} missing: run python3 tools/agbcc_diag/build.py')
    # 1. the normal compile and link (quick_match), which also gives the score
    qm = [sys.executable, str(ROOT / 'tools/quick_match.py'), '--rom', args.rom, args.source, args.address,
          str(args.size), '--work', str(work / 'qm'), '-q']
    for s in args.sup:
        qm += ['--sup', s]
    for i in args.include:
        qm += ['--include', i]
    for d in args.define:
        qm += ['-D', d]
    if args.link_address:
        qm += ['--link-address', args.link_address]
    if args.symbol_map:
        qm += ['--symbol-map', args.symbol_map]
    result = subprocess.run(qm, capture_output=True, text=True)
    print((result.stdout + result.stderr).strip())
    if not (work / 'qm/t.elf').exists():
        return 1
    # 2. the diagnostic compile of the same preprocessed unit
    diag = work / 'diag'
    diag.mkdir(exist_ok=True)
    for old in diag.glob('t.i*'):
        old.unlink()
    (diag / 't.i').write_bytes((work / 'qm/t.i').read_bytes())
    qty_path = diag / 'qty.txt'
    if qty_path.exists():
        qty_path.unlink()
    env = dict(os.environ, AGBCC_QTY_DUMP=str(qty_path))
    run([str(diag_cc), '-O2', '-mthumb-interwork', '-dp', '-dl', '-dg', 't.i', '-o', 't.s'], env=env, cwd=diag)
    run([*AS, '-al=' + str(diag / 't.lst'), str(diag / 't.s'), '-o', str(diag / 't.o')])
    if text_section(diag / 't.o', diag / 'd.bin') != text_section(work / 'qm/t.o', diag / 'n.bin'):
        sys.exit('the diagnostic compiler did not reproduce the pinned output; rebuild tools/agbcc_diag')
    uids = listing_uids((diag / 't.lst').read_text())
    lreg = split_functions((diag / 't.i.lreg').read_text())
    greg = split_functions((diag / 't.i.greg').read_text())

    # 3. locate the analysed function in the linked image
    link = int(args.link_address, 16) if args.link_address else int(args.address, 16)
    address = int(args.address, 16)
    syms = {}
    for line in run(['arm-none-eabi-nm', '-S', str(work / 'qm/t.elf')]).splitlines():
        f = line.split()
        if len(f) == 4 and f[2] in 'Tt':
            syms[f[3]] = (int(f[0], 16) & ~1, int(f[1], 16))
    text_start = link
    # C names renamed with an asm label (`f(...) asm("Symbol")`): dumps use the
    # C name, the ELF the label
    labels = dict(re.findall(r'\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*(?:__asm__|asm)\s*\(\s*"([A-Za-z_.$][\w.$]*)"\s*\)',
                             (work / 'qm/t.i').read_text()))
    for c_name, label in labels.items():
        if label in syms and c_name not in syms:
            syms[c_name] = syms[label]
    if args.function:
        name = args.function
    else:
        cands = [n for n, (a, s) in syms.items() if a == link and n in lreg]
        name = cands[0] if cands else next(iter(lreg))
    if name not in syms or name not in lreg:
        sys.exit(f'function {name} not found (have: {", ".join(lreg)})')
    fstart, fsize = syms[name]
    rel = fstart - text_start
    rom = Path(args.rom).read_bytes()
    gen_all = (work / 'qm/t.bin').read_bytes()
    gen = gen_all[rel:rel + fsize]
    orig_size = min(fsize, args.size - rel) if args.size > rel else fsize
    if args.orig_size:
        orig_size = args.orig_size
    orig = rom[address - BASE + rel:address - BASE + rel + orig_size]
    A = disassemble(orig, fstart, work, 'fo.bin')
    B = disassemble(gen, fstart, work, 'fg.bin')

    # 4. pair the instructions that differ only in registers (and same-length replacements)
    sm = difflib.SequenceMatcher(None, [normalize(t) for _, t in A], [normalize(t) for _, t in B], autojunk=False)
    pairs, structural = [], 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal' or (tag == 'replace' and i2 - i1 == j2 - j1):
            for (oa, ot), (ga, gt) in zip(A[i1:i2], B[j1:j2]):
                if ot != gt:
                    pairs.append((oa, ot, ga, gt, tag))
        else:
            structural += max(i2 - i1, j2 - j1)
    lins = parse_insns(lreg[name])
    gins = parse_insns(greg.get(name, ''))
    info = parse_reg_info(lreg[name])
    g = parse_greg(greg.get(name, ''))
    qtys = parse_qty(qty_path, name)
    qty_of = {r: q for q in qtys for r in q['regs']}
    hard_of = dict(g['disp'])
    for q in qtys:
        for r in q['regs']:
            hard_of.setdefault(r, q['phys'])

    print(f'\nfunction {name}: {len(A)} original / {len(B)} generated instructions, '
          f'{len(pairs)} register-level differences, {structural} structural (not analysed)')
    wants = collections.defaultdict(collections.Counter)
    seen_at = collections.defaultdict(list)
    print('\n# differing instructions (orig | ours | insn uid: pseudos -> our hard reg)')
    for oa, ot, ga, gt, tag in pairs:
        off = ga - text_start
        uid, asm = uids.get(off, (None, ''))
        rtl = lins.get(uid) if uid is not None else None
        ps = pseudos_in(rtl) if rtl else []
        note = ''
        if uid is not None and rtl is None:
            note = ' (reload/late insn: ' + ', '.join(f'{p}' for p in pseudos_in(gins.get(uid, ''))) + ')'
        ps_desc = ' '.join(f'{p}->{HARD_NAME.get(hard_of.get(p, -1), "mem")}' for p in ps)
        print(f'  {oa:08x} {ot:<28} | {gt:<28} | {uid if uid is not None else "-"}: {ps_desc}{note}')
        oregs, gregs = REG_RE.findall(ot), REG_RE.findall(gt)
        if len(oregs) != len(gregs):
            continue
        for o, gr in zip(oregs, gregs):
            if o == gr:
                continue
            holders = [p for p in ps if hard_of.get(p) == REG_NUM[gr]]
            for p in holders:
                wants[p][REG_NUM[o]] += 1
                seen_at[p].append(oa)
            if not holders:
                wants[('hard', gr)][REG_NUM[o]] += 1

    if not wants:
        print('\nno register-level differences to explain')
        return 0
    order = g['order']
    print('\n# pseudos behind the differences')
    for p in sorted((k for k in wants if not isinstance(k, tuple)), key=lambda p: -sum(wants[p].values())):
        describe(p, wants[p], info, g, qtys, qty_of, hard_of, order)
    predict_local(wants, qtys, qty_of)
    for k in (k for k in wants if isinstance(k, tuple)):
        print(f'\n- operand in hard register {k[1]} without a pseudo in its insn (reload register, '
              f'argument or return register); the original uses {fmt_regs(wants[k])}. '
              'Reload registers follow the round-robin order described in patterns.md ("Reload registers").')
    return 0


# ---------------------------------------------------------------- local-alloc model

LOCAL_REGS = range(8)  # LO_REGS: what Thumb local quantities can take


def qty_priority(q):
    return priority(q['refs'], q['death'] - q['birth'], q['size'])


def overlaps(a, b):
    return a['birth'] < b['death'] and b['birth'] < a['death']


def suggested(q):
    return set(q['copy_regs']) | set(q['sugg_regs'])


def local_order(block):
    """block_alloc's final-pass order: priority descending, then quantity number."""
    return sorted(block, key=lambda q: (-qty_priority(q), q['qty']))


def infer_blocked(block):
    """Registers each quantity could not take for reasons outside the quantity
    list (hard registers live over its life: arguments, return values, call
    clobbers). Inferred from the dump: in the final order, every register below
    the one it got that no earlier overlapping quantity held was blocked."""
    blocked = {}
    placed = []
    first = [q for q in block if q['phys'] in suggested(q)]
    for q in first + [q for q in local_order(block) if q not in first]:
        held = {x['phys'] for x in placed if overlaps(x, q)}
        if q['phys'] >= 0:
            blocked[q['qty']] = {r for r in LOCAL_REGS if r < q['phys'] and r not in held}
        else:
            blocked[q['qty']] = set(LOCAL_REGS) - held
        placed.append(q)
    return blocked


def simulate(block, blocked, order=None, fixed=None):
    """Replay local-alloc: quantities placed in their suggested register (the
    first pass) keep it; the others take the lowest register free over their
    whole life, in ORDER (default: the compiler's)."""
    fixed = dict(fixed or {q['qty']: q['phys'] for q in block if q['phys'] in suggested(q)})
    result = dict(fixed)
    for q in order or local_order(block):
        if q['qty'] in result:
            continue
        held = {result[x['qty']] for x in block if x['qty'] in result and overlaps(x, q)}
        free = [r for r in LOCAL_REGS if r not in held and r not in blocked.get(q['qty'], set())]
        result[q['qty']] = free[0] if free else -1
    return result


def need_to_beat(q, rival_pri):
    """Smallest refs (same life) or largest life (same refs) that puts Q ahead."""
    life = q['death'] - q['birth']
    refs = next((n for n in range(q['refs'], 200) if priority(n, life, q['size']) > rival_pri), None)
    shorter = next((l for l in range(life, 1, -1) if priority(q['refs'], l, q['size']) > rival_pri), None)
    return refs, shorter if shorter is not None else 'none (2 is the shortest)'


def predict_local(wants, qtys, qty_of):
    """For the block-local pseudos behind the differences, find the allocation
    order (or the tie) that gives the original's registers, and say which
    source-level change produces it."""
    targets = {}
    for p, want in wants.items():
        if isinstance(p, tuple) or p not in qty_of:
            continue
        q = qty_of[p]
        targets.setdefault((q['block'], q['qty']), collections.Counter()).update(want)
    if not targets:
        return
    print('\n# local-alloc model (block_alloc replayed from the dump)')
    for (b, n), want in sorted(targets.items()):
        block = [x for x in qtys if x['block'] == b]
        q = next(x for x in block if x['qty'] == n)
        goal = want.most_common(1)[0][0]
        blocked = infer_blocked(block)
        base = simulate(block, blocked)
        if base.get(n) != q['phys']:
            print(f'- quantity {n} (block {b}): the replay does not reproduce our register '
                  f'({HARD_NAME.get(base.get(n))} vs {HARD_NAME.get(q["phys"])}); no prediction')
            continue
        name = f'quantity {n} (pseudos {q["regs"]}, block {b})'
        if q['phys'] in suggested(q):
            print(f'- {name} took its suggested register {HARD_NAME.get(q["phys"])} in the first pass '
                  '(a copy to/from that hard register: argument setup, return value, or a tied operand). '
                  'The original lacks that copy or suggestion: compute the value in a different statement '
                  'from the one that passes or returns it, or pass/return a different variable')
            continue
        if goal in blocked.get(n, set()):
            print(f'- {name}: {HARD_NAME.get(goal)} is occupied by a hard register during its life '
                  f'{q["birth"]}..{q["death"]} in our build; the original value must live where '
                  f'{HARD_NAME.get(goal)} is free: shorter (computed after that argument/return value dies) '
                  'or not crossing that call')
            continue
        order = local_order(block)
        # every single move of one quantity to another rank: which give Q its goal?
        moves = []
        for x in order:
            if x['qty'] in {k for k, v in base.items() if v >= 0 and x['phys'] in suggested(x)}:
                continue
            rest = [y for y in order if y is not x]
            for i in range(len(rest) + 1):
                alt = rest[:i] + [x] + rest[i:]
                if alt == order:
                    continue
                r = simulate(block, blocked, alt)
                if r.get(n) == goal:
                    hit = sum(1 for (bb, nn), w in targets.items() if bb == b and r.get(nn) == w.most_common(1)[0][0])
                    moves.append((-hit, abs(order.index(x) - i), x, i, rest, r))
        moves.sort(key=lambda m: (m[0], m[1]))
        if moves:
            _, _, x, i, rest, r = moves[0]
            xp = qty_priority(x)
            if i < len(rest) and order.index(x) > i:
                rival = rest[i]
                verb = 'ahead of'
            else:
                rival = rest[i - 1]
                verb = 'behind'
            rp_ = qty_priority(rival)
            changes = ', '.join(f'quantity {k} {HARD_NAME.get(base[k])}->{HARD_NAME.get(v)}'
                                for k, v in sorted(r.items()) if v != base.get(k))
            print(f'- {name}: gets {HARD_NAME.get(goal)} if quantity {x["qty"]} (pseudos {x["regs"]}, priority {xp}, '
                  f'life {x["birth"]}..{x["death"]}, refs {x["refs"]}) is allocated {verb} quantity {rival["qty"]} '
                  f'(priority {rp_}); that changes {changes}')
            if verb == 'ahead of':
                refs, life = need_to_beat(x, rp_)
                print(f'    needs priority > {rp_}' + (' (a tie: born first wins)' if rp_ == xp else '') +
                      f': refs {x["refs"]} -> {refs} at the same life, or a life of {life} half-insns '
                      f'(now {x["death"] - x["birth"]}; 2 per insn). Source: an extra use of that value, '
                      'computing it closer to its use, or computing the rival earlier/using it later')
            else:
                refs, life = need_to_beat(rival, xp)
                print(f'    i.e. quantity {rival["qty"]} needs priority > {xp}: refs {rival["refs"]} -> {refs} '
                      f'at the same life, or a life of {life} half-insns (now {rival["death"] - rival["birth"]})')
        else:
            print(f'- {name}: no single reordering of this block gives it {HARD_NAME.get(goal)}; the original\'s '
                  'quantities differ (different ties or lifetimes): compare the insn ranges above with the '
                  'original\'s instruction order')
        tied = [x for x in block if x is not q and overlaps(x, q) is False and
                (x['death'] == q['birth'] or q['death'] == x['birth']) and x['phys'] == goal]
        for x in tied:
            print(f'    quantity {x["qty"]} ({HARD_NAME.get(goal)}) ends where this one starts: the original may '
                  'have tied them into one quantity (a two-address operand that dies there, or a copy; '
                  'patterns.md "Two-address destinations")')
        if len(q['regs']) > 1:
            print(f'    this quantity ties pseudos {q["regs"]} (an operand that died in the insn setting the other); '
                  'if the original keeps them apart, the operand order or the narrow-local rule in patterns.md '
                  '"Local allocation" applies')


def fmt_regs(counter):
    return ', '.join(f'{HARD_NAME.get(r, r)} x{n}' for r, n in counter.most_common())


def describe(p, want, info, g, qtys, qty_of, hard_of, order):
    i = info.get(p, {})
    ours = hard_of.get(p, -1)
    target = want.most_common(1)[0][0]
    print(f'\n- pseudo {p}: ours {HARD_NAME.get(ours, "memory")}, original {fmt_regs(want)}; '
          f'{i.get("notes", "")}')
    if p in qty_of:
        q = qty_of[p]
        same = [x for x in qtys if x['block'] == q['block']]
        pri = priority(q['refs'], q['death'] - q['birth'], q['size'])
        print(f'    local-alloc, block {q["block"]}: quantity {q["qty"]} (pseudos {q["regs"]}), refs {q["refs"]}, '
              f'life insns {q["birth"]}..{q["death"]}, priority {pri}, rank {q["rank"]} of {len(same)}; '
              f'copy suggestions {[HARD_NAME.get(r, r) for r in q["copy_regs"]]}, '
              f'suggestions {[HARD_NAME.get(r, r) for r in q["sugg_regs"]]}')
        rivals = [x for x in same if x is not q and x['phys'] == target
                  and x['birth'] < q['death'] and q['birth'] < x['death']]
        for x in rivals:
            xpri = priority(x['refs'], x['death'] - x['birth'], x['size'])
            print(f'    {HARD_NAME.get(target)} is held by quantity {x["qty"]} (pseudos {x["regs"]}), refs {x["refs"]}, '
                  f'life {x["birth"]}..{x["death"]}, priority {xpri}, rank {x["rank"]}')
            advise_local(q, x, pri, xpri)
        if not rivals:
            holder = [x for x in same if x['phys'] == target]
            if holder:
                print(f'    {HARD_NAME.get(target)} is used in this block by quantities '
                      f'{[x["qty"] for x in holder]} whose lives do not overlap this one: the choice comes from '
                      'find_free_reg\'s order (suggested registers first, then the lowest free register)')
            else:
                print(f'    nothing else in the block holds {HARD_NAME.get(target)}: it was skipped because of a '
                      'conflict outside the quantity list (a hard register live across the range, e.g. an '
                      'argument, return value or a global pseudo) or a preference for '
                      f'{HARD_NAME.get(ours)}')
        return
    if p in g['stats']:
        refs, length, size = g['stats'][p]
        pri = priority(refs, length, size)
        rank = order.index(p) if p in order else -1
        print(f'    global-alloc: refs {refs}, live length {length}, priority {pri}, rank {rank} of {len(order)}'
              f'{", crosses " + str(i["calls"]) + " call(s)" if i.get("calls") else ""}')
        rivals = [r for r in g['conflicts'].get(p, []) if r >= FIRST_PSEUDO and r != p and hard_of.get(r) == target]
        for r in rivals:
            rr, rl, rs = g['stats'].get(r, (info.get(r, {}).get('refs', 0), info.get(r, {}).get('live_length', 1), 1))
            rpri = priority(rr, rl, rs)
            kind = 'global' if r in g['global'] else 'local'
            print(f'    {HARD_NAME.get(target)} went to conflicting pseudo {r} ({kind}), refs {rr}, live length {rl}, '
                  f'priority {rpri}, rank {order.index(r) if r in order else "-"}')
            advise_global(p, r, refs, length, pri, rr, rl, rpri, kind)
        if not rivals:
            print(f'    no conflicting pseudo holds {HARD_NAME.get(target)}: a hard-register conflict '
                  '(call-clobbered across a call, an argument/return register live there) or a copy preference '
                  f'steered it to {HARD_NAME.get(ours)}')
        return
    print('    not in the allocation dumps (eliminated or a reload temporary)')


def refs_needed(length, beat, size=1):
    for n in range(1, 200):
        if priority(n, length, size) > beat:
            return n
    return None


def length_needed(refs, beat, size=1):
    for n in range(1, 2000):
        if priority(refs, n, size) <= beat:
            return n - 1 if n > 1 else None
    return None


def advise_local(q, x, pri, xpri):
    if q['copy_sugg'] or x['copy_sugg']:
        print('    first pass: quantities with copy suggestions (a move from/to a hard register or a tied operand) '
              'are placed first, fewest suggestions first; check which of the two has one and whether a '
              'temporary or a different operand order adds or removes it')
    if x['rank'] < q['rank']:
        if pri == xpri:
            print(f'    tie at priority {pri}: quantity {x["qty"]} wins because it is numbered first (born earlier '
                  'in the block). Make this value born first in the block (compute it before the other), or break '
                  'the tie with one more use / a shorter life')
        need = refs_needed(q['death'] - q['birth'], xpri, q['size'])
        life = length_needed(q['refs'], -1, q['size'])
        print(f'    to be allocated before it: refs {q["refs"]} -> {need} with the same life, or a life shorter than '
              f'{q["death"] - q["birth"]} insns (compute it closer to its uses); or lower the rival: fewer uses or '
              'a longer life for it')
    else:
        print('    this quantity was allocated first, yet did not take the register: the register was not free over '
              'its whole life (find_free_reg) or a suggestion steered it; look at hard registers live in the range')


def advise_global(p, r, refs, length, pri, rr, rl, rpri, kind):
    if kind == 'local':
        print('    the rival was allocated by local-alloc before global allocation started: shortening it so that '
              'it no longer overlaps, or making this pseudo local (all uses in one block), changes the outcome')
        return
    if rpri > pri:
        need = refs_needed(length, rpri)
        print(f'    to win: refs {refs} -> {need} at live length {length} (an extra use; uses inside a loop count '
              f'loop-depth times), or a live length below {int(floor_log2(refs) * refs * 10000 / max(rpri, 1))} '
              '(define it later / use it last earlier), or a split variable; or lower the rival\'s priority')
    elif rpri == pri:
        print(f'    tie at priority {pri}: the lower allocno (pseudo {min(p, r)}) is allocated first. Pseudo numbers '
              'follow RTL creation order: declare/assign this variable before the other (or introduce the other '
              'through a later temporary); the constant-pool label count of the unit can also change it '
              '(patterns.md, ".LCn numbering")')
    else:
        print('    this pseudo had the higher priority but the register was already excluded for it '
              '(copy preference of the rival, or a hard-register conflict)')


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--rom', required=True)
    parser.add_argument('source')
    parser.add_argument('address')
    parser.add_argument('size', type=lambda v: int(v, 0))
    parser.add_argument('--function', help='function to analyse (default: the one at the link address)')
    parser.add_argument('--orig-size', type=lambda v: int(v, 0),
                        help='bytes of the original function, when the generated one differs in size')
    parser.add_argument('--sup', action='append', default=[])
    parser.add_argument('--include', action='append', default=[])
    parser.add_argument('-D', dest='define', action='append', default=[])
    parser.add_argument('--symbol-map')
    parser.add_argument('--link-address')
    parser.add_argument('--work', default=str(ROOT / 'build/regalloc-explain'))
    parser.add_argument('--diag-compiler', default=str(ROOT / 'build/toolchain/agbcc_diag'))
    sys.exit(explain(parser.parse_args()))


if __name__ == '__main__':
    main()
