#!/usr/bin/env python3
"""Remove unnecessary register pins and empty asm barriers from a C candidate.

A matching candidate sometimes carries scaffolding that steers agbcc's
register allocator: register pins (`register T x asm("r4")`), empty asm
barriers (`asm("" : "+r"(x))`, `asm("" : : "r"(x))`, `asm volatile("")`)
and empty asm "copies" (`asm("" : "=r"(a) : "0"(b))`, which is `a = b;`
hidden from the optimizer). Many of them turn out to be unnecessary once the
rest of the source is right. This tool removes them greedily and keeps every
removal that does not make the diff score worse (an exact candidate must stay
exact), then writes the minimal version and a JSON report of what remains.

Each removal is semantically neutral C: a pin becomes a plain local, a
barrier is deleted, an empty-asm copy becomes the assignment it stands for.
Sites the tool never touches: file-scope register variables, pins whose
variable is an operand of an instruction-bearing asm statement (the asm
relies on that register), pins to sp/lr/pc, and empty asm statements whose
outputs it cannot turn into plain C. A whole-line comment block directly
above a removed site that talks about registers, pins or barriers is dropped
with it (it justified the scaffolding); `--keep-comments` keeps it.

Search: first remove all sites at once; if that is worse, split the set in
halves recursively (delta-debugging), down to single sites; then retry the
rejected single sites until nothing changes (a removal can enable another).
Every accepted step is verified by a full compile with tools/quick_match.py
(pinned agbcc -O2 -mthumb-interwork). Scores are quick_match's: EXACT, or
the number of differing instructions. A shorter or longer output never wins
over an equal-length one with the same score.

The result is diagnostic until it passes the normal gates: a selected module
still goes through tools/build_function.py and the integrated build. A module
whose `compiler_data_policy` records `input_assembly_sha256` cannot take any
source edit (the reviewed assembly text changes even when the bytes do not);
the tool says so and stops.

    # a WIP candidate, quick_match arguments from undone/index.json
    python3 tools/minimize_pins.py --rom "$RETAIL_ROM" --undone 0x0807A094 \\
        --source undone/0807A094.asm.c --out /tmp/0807A094.min.c
    # a selected module (must stay exact), arguments from the manifest
    python3 tools/minimize_pins.py --rom "$RETAIL_ROM" --module CoreScene34_000799C0 --out /tmp/x.c
    # explicit range and quick_match arguments
    python3 tools/minimize_pins.py --rom "$RETAIL_ROM" cand.c 0x080799C0 1748 --out min.c -- --sup x.s

`--sites` only lists the sites with their kinds and exits (no ROM needed).
"""
import argparse
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x08000000
ASM = r'(?:__asm__|asm)(?:\s+(?:volatile|__volatile__))?'
PIN = re.compile(r'\bregister\s+([^;={}"]*?)\s*(?:__asm__|asm)\s*\(\s*"([a-z]+[0-9]*)"\s*\)')
EMPTY_ASM = re.compile(r'\b' + ASM + r'\s*\(\s*""\s*(?::(?P<ops>[^;]*))?\)\s*;')
INSN_ASM = re.compile(r'\b' + ASM + r'\s*\(\s*"[^"]')
OPERAND = re.compile(r'"([=+&]*)[a-zA-Z0-9]+"\s*\(')
NEVER_UNPIN = {'sp', 'lr', 'pc'}


def balanced(text, start):
    """Index just past the parenthesis group opening at text[start]."""
    depth = 0
    for i in range(start, len(text)):
        if text[i] == '(':
            depth += 1
        elif text[i] == ')':
            depth -= 1
            if depth == 0:
                return i + 1
    return len(text)


def split_operands(group):
    """Split an asm operand list ('"+r"(a), "r"(b)') into (constraint, expression)."""
    out = []
    i = 0
    while True:
        m = OPERAND.search(group, i)
        if not m:
            return out
        end = balanced(group, m.end() - 1)
        constraint = group[m.start() + 1:group.index('"', m.start() + 1)]
        out.append((constraint, group[m.end():end - 1].strip()))
        i = end


def depth_map(text):
    """Brace depth at each position, ignoring comments and string literals."""
    depth = [0] * (len(text) + 1)
    d = 0
    i = 0
    n = len(text)
    while i < n:
        c = text[i]
        if text.startswith('/*', i):
            j = text.find('*/', i + 2)
            j = n if j < 0 else j + 2
            for k in range(i, j):
                depth[k] = d
            i = j
            continue
        if text.startswith('//', i):
            j = text.find('\n', i)
            j = n if j < 0 else j
            for k in range(i, j):
                depth[k] = d
            i = j
            continue
        if c in '"\'':
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == '\\' else 1
            for k in range(i, min(j + 1, n)):
                depth[k] = d
            i = j + 1
            continue
        if c == '{':
            d += 1
        elif c == '}':
            d -= 1
        depth[i] = d
        i += 1
    depth[n] = d
    return depth


def comment_spans(text):
    return [(m.start(), m.end()) for m in re.finditer(r'/\*.*?\*/|//[^\n]*', text, re.S)]


def find_sites(text):
    """Every removable site: dicts with kind, start, end, replacement, label."""
    depth = depth_map(text)
    comments = comment_spans(text)

    def in_comment(pos):
        return any(a <= pos < b for a, b in comments)

    # Variables an instruction-bearing asm statement reads or writes keep their pins.
    asm_operands = set()
    for m in INSN_ASM.finditer(text):
        if in_comment(m.start()):
            continue
        paren = text.index('(', m.start())
        body = text[paren:balanced(text, paren)]
        for _, expr in split_operands(body):
            asm_operands.update(re.findall(r'[A-Za-z_]\w*', expr))

    sites = []
    for m in PIN.finditer(text):
        if in_comment(m.start()) or depth[m.start()] == 0:
            continue
        decl, reg = m.group(1), m.group(2)
        pointer = re.search(r'\(\s*\*+\s*(?:const\s+|volatile\s+)*([A-Za-z_]\w*)\s*\)\s*\(', decl)  # T (*name)(...)
        names = [pointer.group(1)] if pointer else re.findall(r'[A-Za-z_]\w*', decl)
        var = names[-1] if names else ''
        if reg in NEVER_UNPIN or var in asm_operands:
            continue
        sites.append({'kind': 'pin', 'start': m.start(), 'end': m.end(), 'replacement': decl,
                      'var': var, 'register': reg, 'line': text.count('\n', 0, m.start()) + 1,
                      'text': m.group(0)})
    for m in EMPTY_ASM.finditer(text):
        if in_comment(m.start()):
            continue
        ops = m.group('ops') or ''
        parts = ops.split(':')
        outputs = split_operands(parts[0]) if ops else []
        inputs = split_operands(parts[1]) if len(parts) > 1 else []
        line_start = text.rfind('\n', 0, m.start()) + 1
        line_end = text.find('\n', m.end())
        line_end = len(text) if line_end < 0 else line_end
        before, after = text[line_start:m.start()], text[m.end():line_end]
        alone = not before.strip() and (after.strip() in ('', '\\') or after.strip().startswith('//'))
        if alone:
            # The statement owns its line (a trailing // comment goes with it).
            start, end, indent, newline = line_start, min(line_end + 1, len(text)), before, '\n'
        else:
            # It shares a line with other code: drop it and the blanks before it.
            start = m.start() - (len(before) - len(before.rstrip(' \t')))
            end, indent, newline = m.end(), ' ', ''
        replacement = ''
        kind = 'barrier'
        if any('=' in c for c, _ in outputs):
            # `"=r"(a) : "0"(b)` is `a = b;`; anything else is not plain C we can write.
            assigns = []
            for n, (c, expr) in enumerate(outputs):
                if '+' in c:
                    continue
                tied = [e for ic, e in inputs if ic == str(n)]
                if len(tied) != 1:
                    assigns = None
                    break
                assigns.append(f'{expr} = {tied[0]};')
            if assigns is None:
                continue
            kind = 'copy'
            replacement = indent + ' '.join(assigns) + newline
        vars_ = sorted({v for _, e in outputs + inputs for v in re.findall(r'[A-Za-z_]\w*', e)})
        sites.append({'kind': kind, 'start': start, 'end': end, 'replacement': replacement,
                      'var': ','.join(vars_), 'line': text.count('\n', 0, m.start()) + 1,
                      'text': m.group(0).strip()})
    sites.sort(key=lambda s: s['start'])
    for i, s in enumerate(sites):
        s['id'] = i
    return sites


def apply(text, sites, remove):
    out = []
    pos = 0
    for s in sites:
        if s['id'] in remove:
            out.append(text[pos:s['start']])
            out.append(s['replacement'])
            pos = s['end']
    out.append(text[pos:])
    return ''.join(out)


REGISTER_WORDS = re.compile(r'\b(?:[rR]\d{1,2}|sl|ip|lr|pin\w*|barrier\w*|asm|register\w*|constraint\w*)\b')


def stale_comment_lines(text, sites, removed):
    """Line indexes of whole-line comment blocks that sit directly above a
    removed site and talk about registers, pins or barriers: they justified
    the scaffolding and would mislead once it is gone."""
    lines = text.split('\n')
    drop = set()
    for s in sites:
        if s['id'] not in removed:
            continue
        end = s['line'] - 2  # the line above the site
        if end < 0 or not lines[end].strip().endswith('*/') and not lines[end].strip().startswith('//'):
            continue
        start = end
        if lines[end].strip().startswith('//'):
            while start > 0 and lines[start - 1].strip().startswith('//'):
                start -= 1
        else:
            while start >= 0 and '/*' not in lines[start]:
                start -= 1
            if start < 0 or lines[start][:lines[start].index('/*')].strip():
                continue  # the comment starts after code on its line
        block = '\n'.join(lines[start:end + 1])
        if REGISTER_WORDS.search(block):
            drop.update(range(start, end + 1))
    return drop


def apply_clean(text, sites, removed):
    """apply(), and drop the comment blocks that only justified removed sites."""
    drop = stale_comment_lines(text, sites, removed)
    if drop:
        marker = '\x00DROP\x00'
        lines = text.split('\n')
        text = '\n'.join(marker if i in drop else line for i, line in enumerate(lines))
        new_sites = find_sites(text)
        assert len(new_sites) == len(sites), 'comment removal changed the sites'
        sites = new_sites  # same sites, same order: removed ids stay valid
    out = apply(text, sites, removed)
    return '\n'.join(l for l in out.split('\n') if l != marker) if drop else out


class Scorer:
    def __init__(self, rom, address, size, extra, suffix, work):
        self.rom, self.address, self.size, self.extra = rom, address, size, extra
        self.suffix = suffix
        self.work = Path(work)
        self.work.mkdir(parents=True, exist_ok=True)
        self.calls = 0

    def __call__(self, text):
        """(rank, score, |size delta|): lower is better; (0, 0, 0) is exact."""
        self.calls += 1
        src = self.work / ('candidate' + self.suffix)
        src.write_text(text)
        r = subprocess.run([sys.executable, str(ROOT / 'tools/quick_match.py'), '--rom', self.rom, str(src),
                            self.address, str(self.size), '--work', str(self.work / 'qm'), '-q', *self.extra],
                           capture_output=True, text=True, cwd=ROOT)
        m = re.search(r'gen (\d+) orig (\d+) (EXACT|DIFF)', r.stdout)
        if not m:
            return (2, 10 ** 6, 0)
        if m.group(3) == 'EXACT':
            return (0, 0, 0)
        score = re.search(r'SCORE (\d+)', r.stdout)
        return (1, int(score.group(1)) if score else 10 ** 6, abs(int(m.group(1)) - self.size))


def minimize(text, score, log=print):
    sites = find_sites(text)
    best = start = score(text)
    log(f'start {fmt(best)}, {len(sites)} sites')
    removed = set()
    if start[0] == 2:
        log('the unmodified candidate does not build: nothing removed')
        return text, start, best, sites, removed

    def attempt(ids):
        nonlocal best
        trial = removed | set(ids)
        s = score(apply(text, sites, trial))
        if s <= best:
            removed.update(ids)
            if s < best:
                log(f'  improved to {fmt(s)}')
            best = s
            return True
        return False

    def split(ids):
        if not ids or attempt(ids):
            return
        if len(ids) > 1:
            half = len(ids) // 2
            split(ids[:half])
            split(ids[half:])

    split([s['id'] for s in sites])
    changed = True
    while changed:
        changed = False
        for s in sites:
            if s['id'] not in removed and attempt([s['id']]):
                changed = True
    remaining = [s for s in sites if s['id'] not in removed]
    log(f'final {fmt(best)}: removed {len(removed)}, kept {len(remaining)} ({score.calls} compiles)')
    return apply(text, sites, removed), start, best, sites, removed


def fmt(s):
    return 'EXACT' if s[0] == 0 else ('no build' if s[0] == 2 else f'score {s[1]}' + (f' (size off {s[2]})' if s[2] else ''))


def summary(sites, removed, start, final):
    keep = [s for s in sites if s['id'] not in removed]
    return {'start': fmt(start), 'final': fmt(final), 'sites': len(sites), 'removed': len(removed),
            'remaining': [{'kind': s['kind'], 'line': s['line'], 'var': s['var'],
                           **({'register': s['register']} if 'register' in s else {}), 'text': s['text']}
                          for s in keep]}


def module_args(name):
    config = json.loads((ROOT / 'config/completed-build.json').read_text())
    for m in config['modules']:
        if m['name'] == name:
            break
    else:
        sys.exit(f'no module {name}')
    policy = m.get('compiler_data_policy')
    if isinstance(policy, dict) and policy.get('input_assembly_sha256'):
        sys.exit(f'{name}: its data policy pins the compiler assembly text; any source edit breaks it')
    extra = []
    if m.get('external_symbol_supplement'):
        extra += ['--sup', str(ROOT / m['external_symbol_supplement'])]
    if m.get('compiler'):
        extra += ['--compiler', m['compiler']]
    for flag in m.get('compiler_flags', []):
        if flag.startswith('-D'):
            extra += ['-D', flag[2:]]  # a preprocessor define (quick_match preprocesses with clang)
        elif flag not in ('-O2', '-mthumb-interwork'):
            extra += ['--cflag', flag]
    if not m.get('external_symbols', True):
        extra += ['--no-external-symbols']
    if m.get('trailing_alignment_bytes'):
        extra += ['--trailing', str(m['trailing_alignment_bytes'])]
    if m.get('runtime_address') or m.get('link_address'):
        extra += ['--link-address', hex(m.get('runtime_address') or m.get('link_address'))]
    return m['source'], hex(BASE + m['offset']), m['size'], extra


def undone_args(address, source):
    index = json.loads((ROOT / 'undone/index.json').read_text())
    for c in index['candidates']:
        if int(c['address'], 16) == int(address, 16):
            break
    else:
        sys.exit(f'no undone entry {address}')
    extra = c.get('quick_match_args') or []
    if source and source != c['source']:
        for alt in c.get('alternatives', []):
            if isinstance(alt, dict) and alt.get('source') == source:
                extra = alt.get('quick_match_args') or extra
    extra = [str(ROOT / a) if a.startswith('undone/') else a for a in extra]
    return source or c['source'], c['address'], c['original_bytes'], extra


def census():
    """data/pin-census.json: the sites left in every selected C source"""
    path = ROOT / 'data/pin-census.json'
    data = json.loads(path.read_text())
    config = json.loads((ROOT / 'config/completed-build.json').read_text())
    rows = []
    for source in sorted({m['source'] for m in config['modules'] if m['source'].endswith('.c')}):
        sites = find_sites((ROOT / source).read_text())
        if sites:
            pins = sum(s['kind'] == 'pin' for s in sites)
            rows.append({'source': source, 'remaining': len(sites), 'pins': pins,
                         'barriers': len(sites) - pins})
    data.update(schema='pin-census-v2', tool='tools/minimize_pins.py --census', sources=rows,
                note='Register pins and empty asm barriers left in the selected sources. Pins that '
                     'feed instruction-bearing asm are not counted.')
    data.pop('generated', None)
    path.write_text(json.dumps(data, indent=1) + '\n')
    print(f"{len(rows)} sources, {sum(r['remaining'] for r in rows)} sites "
          f"({sum(r['pins'] for r in rows)} pins)")


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--rom')
    p.add_argument('--module', help='selected module name (config/completed-build.json)')
    p.add_argument('--undone', metavar='ADDR', help='WIP candidate address (undone/index.json)')
    p.add_argument('--source', help='with --undone/--module: the file to minimize (default: the entry\'s)')
    p.add_argument('--out', help='write the minimal version here')
    p.add_argument('--json', help='write the report here')
    p.add_argument('--keep-comments', action='store_true',
                   help='keep register/pin comment blocks directly above removed sites (default: drop them)')
    p.add_argument('--sites', action='store_true', help='only list the removable sites')
    p.add_argument('--work', default=None)
    p.add_argument('--census', action='store_true', help='recount the sites of every selected source into data/pin-census.json')
    p.add_argument('positional', nargs='*', help='SOURCE ADDRESS SIZE [-- quick_match args]')
    args, rest = p.parse_known_args()
    rest = [a for a in rest if a != '--']
    if args.census:
        census()
        return 0
    if args.module:
        source, address, size, extra = module_args(args.module)
    elif args.undone:
        source, address, size, extra = undone_args(args.undone, args.source)
    else:
        if len(args.positional) < 3:
            p.error('give SOURCE ADDRESS SIZE, --module or --undone')
        source, address, size = args.positional[0], args.positional[1], int(args.positional[2], 0)
        extra = []
    source = args.source or source
    extra += rest
    text = (ROOT / source).read_text() if not Path(source).is_absolute() else Path(source).read_text()
    if args.sites:
        for s in find_sites(text):
            print(f"{s['line']:5d} {s['kind']:7s} {s['var']:24s} {s['text'][:70]}")
        return 0
    if not args.rom:
        p.error('--rom is required')
    work = args.work or tempfile.mkdtemp(prefix='minimize_pins_')
    scorer = Scorer(args.rom, address, size, extra, Path(source).suffix, work)
    result, start, best, sites, removed = minimize(text, scorer)
    report = {'source': str(source), 'address': address, 'size': size, **summary(sites, removed, start, best)}
    if args.out:
        if not args.keep_comments:
            result = apply_clean(text, sites, removed)
        Path(args.out).write_text(result)
    if args.json:
        Path(args.json).write_text(json.dumps(report, indent=1) + '\n')
    else:
        print(json.dumps({k: v for k, v in report.items() if k != 'remaining'}))
        for r in report['remaining']:
            print(f"  kept {r['kind']} line {r['line']}: {r['text'][:80]}")
    return 0


if __name__ == '__main__':
    sys.exit(main())
