#!/usr/bin/env python3
"""Replace register pins with plain-C source shapes that keep a module exact.

tools/minimize_pins.py only *deletes* scaffolding. A pin that it cannot
delete usually stands in for a different source shape: the value was read
straight from memory instead of through a narrow local, the expression was
written in one statement instead of two, the operands were in the other
order, or the local had another width (see patterns.md, "Local allocation
(scratch registers)"). This tool tries those shapes mechanically for each
pin and keeps the first rewrite under which the module stays exact.

For every pin site (by default only pins to r0-r3; `--all-registers` for
every pin), it builds a *base*: the pin removed, alone and together with
every empty asm barrier that mentions its variable (and the pins and
barriers connected to those through shared barriers). On each base it
tries, in this order, and then pairs of them (greedy, best score first):

* inline: a local with one definition `v = E;` (initializer or one
  assignment statement) and no other write is replaced by `E` at its uses
  (parenthesized unless E is a plain name, member chain or `*name`);
* merge: `v = A; v OP= B;` becomes `v = A OP B;`;
* commute: `v = A OP B;` becomes `v = B OP A;` for `| & ^ + *`;
* width: the local's integer type becomes u32, s32, u16, s16, u8 or s8;
* swap: the definition statement is exchanged with the simple statement
  just before or after it.

Each candidate is compiled and compared with tools/quick_match.py (pinned
agbcc -O2 -mthumb-interwork, the module's supplement, defines and link
address). Byte identity with the original is the correctness criterion: a
rewrite that changed the meaning would change the code. A rewrite that
adds an agbcc warning is rejected. After a pin is replaced, the remaining
sites are retried by minimize_pins' deletion search.

Diagnostic until the normal gates pass (tools/build_function.py, the
integrated build).

    python3 tools/rewrite_pins.py --rom "$RETAIL_ROM" --module IsolatedCore57_00028C34 --out new.c
    python3 tools/rewrite_pins.py --rom "$RETAIL_ROM" --module NAME --in-place --json report.json
"""
import argparse
import itertools
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import minimize_pins as mp  # noqa: E402

SCRATCH = {'r0', 'r1', 'r2', 'r3'}
INT_TYPES = ['u32', 's32', 'u16', 's16', 'u8', 's8']
KEYWORDS = {'if', 'else', 'for', 'while', 'do', 'switch', 'case', 'default', 'return', 'goto', 'break',
            'continue', 'asm', '__asm__', 'register', 'static', 'const', 'volatile', 'struct', 'union',
            'enum', 'typedef', 'unsigned', 'signed', 'int', 'char', 'short', 'long', 'void', 'sizeof'}
ATOM = re.compile(r'^(?:\*\s*)?[A-Za-z_]\w*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*|\s*\[[^\[\];]*\])*$|^-?(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*$')


# ---------------------------------------------------------------- C text helpers

def code_mask(text):
    """Copy of text with comments and string/char literals blanked (same length)."""
    out = list(text)
    i, n = 0, len(text)
    while i < n:
        if text.startswith('/*', i):
            j = text.find('*/', i + 2)
            j = n if j < 0 else j + 2
        elif text.startswith('//', i):
            j = text.find('\n', i)
            j = n if j < 0 else j
        elif text[i] in '"\'':
            q = text[i]
            j = i + 1
            while j < n and text[j] != q:
                j += 2 if text[j] == '\\' else 1
            j = min(j + 1, n)
        else:
            i += 1
            continue
        for k in range(i, j):
            if out[k] != '\n':
                out[k] = ' '
        i = j
    return ''.join(out)


def statements(text):
    """Simple statements: (start, end) spans ending at ';' at paren depth 0,
    starting after the previous ';', '{' or '}' (leading blanks skipped)."""
    code = code_mask(text)
    spans = []
    depth = 0
    start = 0
    for i, c in enumerate(code):
        if c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
        elif depth == 0 and c in '{}':
            start = i + 1
        elif depth == 0 and c == ';':
            s = start
            while s < i and code[s].isspace():
                s += 1
            spans.append((s, i + 1))
            start = i + 1
    return spans


def functions(text):
    """(name, body_start, body_end) of every function definition (body inside the braces)."""
    code = code_mask(text)
    out = []
    depth = 0
    for i, c in enumerate(code):
        if c == '{':
            if depth == 0:
                head = code[:i].rstrip()
                m = re.search(r'([A-Za-z_]\w*)\s*\([^;{}]*\)\s*(?:asm\s*\([^)]*\)\s*)?$', head)
                if head.endswith(')') and m:
                    open_at, name = i, m.group(1)
                else:
                    open_at, name = None, None
            depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0 and name:
                out.append((name, open_at + 1, i))
                name = None
    return out


def function_at(text, pos):
    return next((f for f in functions(text) if f[1] <= pos < f[2]), None)


def first_word(stmt):
    m = re.match(r'\s*([A-Za-z_]\w*)', stmt)
    return m.group(1) if m else ''


def is_simple(text, span):
    s = text[span[0]:span[1]]
    code = code_mask(s)
    w = first_word(code)
    if w in KEYWORDS or 'asm' in code or '{' in code or '}' in code:
        return False
    if re.match(r'\s*[A-Za-z_]\w*(?:\s*\*)*\s+\**\s*[A-Za-z_]\w*\s*(?:=|;|\[)', code) and \
            not re.match(r'\s*[A-Za-z_]\w*\s*(?:[-+*/%&|^]|<<|>>)?=', code):
        return False  # a declaration
    return True


def uses(text, var):
    code = code_mask(text)
    return [m.start() for m in re.finditer(r'(?<![\w.>])' + re.escape(var) + r'\b', code)
            if not code[max(0, m.start() - 2):m.start()].endswith(('->', '.'))]


def declaration(text, var):
    """Span of a standalone declaration `T var;` or `T var = E;` (one declarator)."""
    code = code_mask(text)
    for m in re.finditer(r'(?m)(?:^|(?<=[;{}]))[ \t]*((?:(?:const|volatile|unsigned|signed|struct|union|enum)\s+)*'
                         r'[A-Za-z_]\w*(?:\s+|\s*\*+\s*))(' + re.escape(var) + r')\s*(=|;)', code):
        if first_word(m.group(1)) in ('return', 'goto', 'case'):
            continue
        end = m.end()
        if m.group(3) == '=':
            depth = 0
            while end < len(code):
                c = code[end]
                if c in '([{':
                    depth += 1
                elif c in ')]}':
                    depth -= 1
                elif c in ',;' and depth == 0:
                    break
                end += 1
            if end >= len(code) or code[end] != ';':
                continue
            end += 1
        line_start = m.start()
        line_end = end
        while line_end < len(text) and text[line_end] in ' \t':
            line_end += 1
        if line_end < len(text) and text[line_end] == '\n':
            line_end += 1
        return {'start': m.start(1), 'end': end, 'line_start': line_start, 'line_end': line_end,
                'type': m.group(1).strip(), 'init': m.group(3) == '=',
                'rhs': text[m.end(3):end - 1].strip() if m.group(3) == '=' else None}
    return None


def assignments(text, var):
    """Simple statements `var = E;`, `var OP= E;`, `var++;` and `++var;`."""
    out = []
    for s, e in statements(text):
        stmt = text[s:e]
        m = re.match(r'(' + re.escape(var) + r')\s*((?:[-+*/%&|^]|<<|>>)?=)(?!=)\s*(.*);$', stmt, re.S)
        if m:
            out.append({'start': s, 'end': e, 'op': m.group(2), 'rhs': m.group(3).strip()})
        elif re.match(r'(?:\+\+|--)\s*' + re.escape(var) + r'\s*;$|' + re.escape(var) + r'\s*(?:\+\+|--)\s*;$', stmt):
            out.append({'start': s, 'end': e, 'op': '++', 'rhs': ''})
    return out


def remove_line(text, start, end):
    """Delete text[start:end]; if that leaves a blank line, delete the line."""
    ls = text.rfind('\n', 0, start) + 1
    le = text.find('\n', end)
    le = len(text) if le < 0 else le
    if not text[ls:start].strip() and not text[end:le].strip():
        return text[:ls] + text[le + 1:]
    return text[:start] + text[end:].lstrip(' \t') if not text[start - 1:start].isspace() else text[:start] + text[end:]


def wrap(expr):
    expr = expr.strip()
    return expr if ATOM.match(expr) else '(' + expr + ')'


def top_level_binary(expr):
    """(left, op, right) for the last top-level occurrence of the lowest-precedence
    commutative operator, if the whole expression is such a binary expression."""
    code = code_mask(expr)
    for ops in (['|'], ['^'], ['&'], ['+'], ['*']):
        depth = 0
        hit = None
        for i, c in enumerate(code):
            if c in '([':
                depth += 1
            elif c in ')]':
                depth -= 1
            elif depth == 0 and c in ops:
                prev = code[i - 1] if i else ''
                nxt = code[i + 1] if i + 1 < len(code) else ''
                if c in '|&' and (prev == c or nxt == c or nxt == '='):
                    continue
                if c in '+' and (prev == '+' or nxt == '+' or nxt == '='):
                    continue
                left = code[:i].rstrip()
                if not left or left[-1] in '+-*/%&|^<>=!~(,?:':
                    continue  # unary use (dereference, address-of, sign)
                if c == '*' and re.search(r'\(\s*[A-Za-z_][\w\s]*\*?\s*\)\s*$', left):
                    continue
                hit = i
        if hit is not None:
            # an operator of lower precedence at depth 0 makes the split wrong
            low = {'|': '?:=,', '^': '?:=,|', '&': '?:=,|^', '+': '?:=,|^&<>', '*': '?:=,|^&<>+-'}[ops[0]]
            depth = 0
            bad = False
            for i, c in enumerate(code):
                if c in '([':
                    depth += 1
                elif c in ')]':
                    depth -= 1
                elif depth == 0 and c in low:
                    bad = True
            if bad:
                return None
            return expr[:hit].strip(), ops[0], expr[hit + 1:].strip()
    return None


# ---------------------------------------------------------------- transforms

def t_inline(text, var):
    decl = declaration(text, var)
    if not decl:
        return None
    asg = assignments(text, var)
    if decl['init']:
        if asg:
            return None
        rhs, def_span = decl['rhs'], None
    else:
        if len(asg) != 1 or asg[0]['op'] != '=':
            return None
        rhs, def_span = asg[0]['rhs'], (asg[0]['start'], asg[0]['end'])
    if re.search(r'(?<![\w.>])' + re.escape(var) + r'\b', code_mask(rhs)):
        return None
    code = code_mask(text)
    if re.search(r'&\s*' + re.escape(var) + r'\b', code):
        return None
    occ = [p for p in uses(text, var) if not (decl['start'] <= p < decl['end'])
           and not (def_span and def_span[0] <= p < def_span[1])]
    if not occ or any(code[p + len(var):].lstrip().startswith(('++', '--')) for p in occ):
        return None
    if any(code[:p].rstrip().endswith(('++', '--')) for p in occ):
        return None
    repl = wrap(rhs)
    out = text
    for p in sorted(occ, reverse=True):
        out = out[:p] + repl + out[p + len(var):]
    # remove the definition statement, then the declaration (both precede all uses)
    spans = [(decl['start'], decl['end'])] + ([def_span] if def_span else [])
    for s, e in sorted(spans, reverse=True):
        if s > min(occ):
            return None
        out = remove_line(out, s, e)
    return out


PLAIN_DECL = re.compile(r'(?:(?:const|volatile|unsigned|signed|struct|union|enum)\s+)*[A-Za-z_]\w*'
                        r'(?:\s+|\s*\*+\s*)[A-Za-z_]\w*(?:\s*,\s*\**\s*[A-Za-z_]\w*)*\s*;')


def t_merge(text, var):
    """`v = A; v OP= B;` -> `v = A OP B;`, and `v = A; v = E(v);` (v once in E)
    -> `v = E(A);`; also with `T v = A;`. Only declarations without an
    initializer may stand between the two statements."""
    asg = assignments(text, var)
    stmts = statements(text)
    firsts = [a for a in asg if a['op'] == '=']
    decl = declaration(text, var)
    if decl and decl['init']:
        firsts.append({'start': decl['start'], 'end': decl['end'], 'rhs': decl['rhs'], 'decl': decl})
    pattern = r'(?<![\w.>])' + re.escape(var) + r'\b'
    for a in firsts:
        nxt = [st for st in stmts if st[0] >= a['end'] and not PLAIN_DECL.fullmatch(text[st[0]:st[1]].strip())]
        if not nxt:
            continue
        b = next((x for x in asg if x['start'] == nxt[0][0]), None)
        if not b:
            continue
        between = code_mask(text[a['end']:b['start']])
        if PLAIN_DECL.sub('', between).strip():
            continue
        selfrefs = len(re.findall(pattern, code_mask(b['rhs'])))
        if b['op'] in ('|=', '&=', '^=', '+=', '-=', '*=', '<<=', '>>=') and not selfrefs:
            rhs = f"{wrap(a['rhs'])} {b['op'][:-1]} {wrap(b['rhs'])}"
        elif b['op'] == '=' and selfrefs == 1:
            m = re.search(pattern, code_mask(b['rhs']))
            rhs = b['rhs'][:m.start()] + wrap(a['rhs']) + b['rhs'][m.end():]
        else:
            continue
        merged = f"{a['decl']['type']} {var} = {rhs};" if a.get('decl') else f"{var} = {rhs};"
        out = remove_line(text, b['start'], b['end'])
        return out[:a['start']] + merged + out[a['end']:]
    return None


def t_commute(text, var):
    out = []
    candidates = [a for a in assignments(text, var) if a['op'] == '=']
    decl = declaration(text, var)
    if decl and decl['init']:
        candidates.append({'start': decl['start'], 'end': decl['end'], 'rhs': decl['rhs'], 'decl': True})
    for a in candidates:
        split = top_level_binary(a['rhs'])
        if not split:
            continue
        left, op, right = split
        new_rhs = f'{right} {op} {left}'
        seg = text[a['start']:a['end']]
        i = seg.rindex(a['rhs'])
        out.append(text[:a['start']] + seg[:i] + new_rhs + seg[i + len(a['rhs']):] + text[a['end']:])
    return out


def t_width(text, var):
    decl = declaration(text, var)
    if not decl or decl['type'] not in INT_TYPES:
        return []
    out = []
    for t in INT_TYPES:
        if t != decl['type']:
            out.append(text[:decl['start']] + t + text[decl['start'] + len(decl['type']):])
    return out


def t_swap(text, var):
    stmts = statements(text)
    targets = [(a['start'], a['end']) for a in assignments(text, var)]
    out = []
    for t in targets:
        if t not in stmts:
            continue
        i = stmts.index(t)
        for j in (i - 1, i + 1):
            if not 0 <= j < len(stmts):
                continue
            a, b = sorted((stmts[i], stmts[j]))
            between = code_mask(text[a[1]:b[0]])
            if between.strip() or not is_simple(text, a) or not is_simple(text, b):
                continue
            out.append(text[:a[0]] + text[b[0]:b[1]] + text[a[1]:b[0]] + text[a[0]:a[1]] + text[b[1]:])
    return out


class Region:
    """Restricts the transforms to one function body of the unit."""

    def __init__(self, name):
        self.name = name

    def split(self, text):
        f = next((f for f in functions(text) if f[0] == self.name), None)
        if f is None:
            return None
        return text[:f[1]], text[f[1]:f[2]], text[f[2]:]


SIMPLIFY = ('inline', 'merge')


def transforms(text, vars_, kinds=('inline', 'merge', 'commute', 'width', 'swap'), region=None):
    if region is not None:
        parts = region.split(text)
        if parts is None:
            return
        head, body, tail = parts
        for name, cand in transforms(body, vars_, kinds):
            yield name, head + cand + tail
        return
    for v in vars_:
        if 'inline' in kinds:
            r = t_inline(text, v)
            if r:
                yield f'inline {v}', r
        if 'merge' in kinds:
            r = t_merge(text, v)
            if r:
                yield f'merge {v}', r
    for v in vars_:
        if 'commute' in kinds:
            for r in t_commute(text, v):
                yield f'commute {v}', r
        if 'width' in kinds:
            for r in t_width(text, v):
                d = declaration(r, v)
                yield f'width {v} -> {d["type"] if d else "?"}', r
        if 'swap' in kinds:
            for r in t_swap(text, v):
                yield f'swap {v}', r


def definitions(text, var):
    rhs = [a['rhs'] for a in assignments(text, var)]
    d = declaration(text, var)
    if d and d['init']:
        rhs.append(d['rhs'])
    return rhs


def names_in(expr):
    return {n for n in re.findall(r'(?<![\w.>])[A-Za-z_]\w*\b', code_mask(expr)) if n not in KEYWORDS}


def related_vars(text, vars_, region=None):
    """vars_, the locals named in their definitions, and the locals whose
    definitions name one of vars_ (one level each way)."""
    if region is not None:
        parts = region.split(text)
        if parts is None:
            return list(vars_)
        text = parts[1]
    out = set(vars_)
    for v in vars_:
        for e in definitions(text, v):
            out |= {n for n in names_in(e) if declaration(text, n)}
    code = code_mask(text)
    for m in re.finditer(r'(?<![\w.>])([A-Za-z_]\w*)\s*(?:[-+*/%&|^]|<<|>>)?=(?!=)', code):
        n = m.group(1)
        if n in out or n in KEYWORDS:
            continue
        if any(names_in(e) & set(vars_) for e in definitions(text, n)) and declaration(text, n):
            out.add(n)
    return sorted(out)


def simplified_states(text, vars_, region, limit=40):
    """Every state reachable by inline/merge steps on the related variables
    (breadth first, at most LIMIT states), with the steps taken."""
    states = [([], text)]
    seen = {text}
    i = 0
    while i < len(states) and len(states) < limit:
        steps, cur = states[i]
        i += 1
        for name, cand in transforms(cur, related_vars(cur, vars_, region), SIMPLIFY, region):
            if cand not in seen and len(states) < limit:
                seen.add(cand)
                states.append((steps + [name], cand))
    return states


def tidy(text):
    """Cosmetic clean-up of what inlining leaves: `*(&x)` -> `x`, doubled
    parentheses, parentheses around a whole `if`/`while` condition or a
    whole call argument, and runs of blanks inside a line. Meaning-preserving;
    the caller re-checks the bytes anyway."""
    code = code_mask(text)
    out = text
    # *(&lvalue) and *((&lvalue))
    out = re.sub(r'\*\(\(?&\s*([A-Za-z_]\w*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*)*)\)?\)', r'\1', out)
    changed = True
    while changed:
        changed = False
        code = code_mask(out)
        for i in range(len(code) - 1):
            if code[i] == '(' and code[i + 1] == '(':
                j = mp.balanced(code, i)
                k = mp.balanced(code, i + 1)
                if k == j - 1:
                    # `((E))`: drop the inner pair unless the outer one belongs to a cast or call
                    out = out[:i + 1] + out[i + 2:k - 1] + out[k:]
                    changed = True
                    break
    return out


# ---------------------------------------------------------------- search

def barrier_closure(sites, pin):
    """The pin plus every barrier/copy connected to its variable through shared
    variables, and the pins of those variables."""
    vars_ = {pin['var']}
    chosen = {pin['id']}
    changed = True
    while changed:
        changed = False
        for s in sites:
            if s['id'] in chosen:
                continue
            names = set(s['var'].split(','))
            if s['kind'] in ('barrier', 'copy') and names & vars_:
                chosen.add(s['id'])
                vars_ |= names
                changed = True
            elif s['kind'] == 'pin' and s['var'] in vars_:
                chosen.add(s['id'])
                changed = True
    return chosen, vars_


class Checker:
    def __init__(self, scorer, compiler):
        self.scorer = scorer
        self.compiler = compiler
        self.cache = {}
        self.target = (0, 0, 0)

    def warnings(self, text):
        work = self.scorer.work
        i = work / 'qm/t.i'
        if not i.exists():
            return None
        r = subprocess.run([self.compiler, '-O2', '-mthumb-interwork', '-Wuninitialized', '-Wall',
                            str(i), '-o', str(work / 'w.s')], capture_output=True, text=True)
        return len([l for l in r.stderr.splitlines() if 'warning' in l])

    def __call__(self, text):
        if text not in self.cache:
            score = self.scorer(text)
            warn = self.warnings(text) if score <= self.target else None
            self.cache[text] = (score, warn)
        return self.cache[text]


def try_pin(text, pin, sites, check, base_warn, log, beam=4, budget=None):
    """Search plain-C replacements for one pin; (text, steps) or (None, None).

    For each base (the pin removed; the pin and its barrier closure removed):
    every inline/merge simplification of the related variables, then one
    commute/width/swap step on each, then one more step of any kind on the
    best BEAM states."""
    closure, cvars = barrier_closure(sites, pin)
    fn = function_at(text, pin['start'])
    if fn is None:
        return None, None
    region = Region(fn[0])
    bases = [('unpin', {pin['id']}, [pin['var']])]
    if closure != {pin['id']}:
        bases.append(('unpin+barriers', closure, sorted(cvars)))
    # also the pins (and their barriers) of the variables related to these
    unpinned = mp.apply(text, sites, closure | {s['id'] for s in sites if s['kind'] == 'pin'})
    names = set(related_vars(unpinned, sorted(cvars), region)) | cvars
    wider, wvars = set(closure), set(cvars)
    for s in sites:
        if s['kind'] == 'pin' and s['var'] in names and s['id'] not in wider:
            c2, v2 = barrier_closure(sites, s)
            wider |= c2
            wvars |= v2
    if wider != closure:
        bases.append(('unpin related', wider, sorted(wvars)))

    def good(s, w):
        return s <= check.target and w is not None and w <= base_warn

    pool = []
    seen = set()

    class Exhausted(Exception):
        pass

    def visit(cand, steps):
        if cand in seen:
            return None
        if budget is not None and len(seen) >= budget:
            raise Exhausted
        seen.add(cand)
        s, w = check(cand)
        if good(s, w):
            log(f'  {" + ".join(steps)}: EXACT')
            return cand, steps
        if s[0] == 1:
            pool.append((s, cand, steps, vars_))
        return None

    try:
        for label, removed, vars_ in bases:
            base = mp.apply_clean(text, sites, removed)
            for pre, start in simplified_states(base, vars_, region):
                hit = visit(start, [label] + pre)
                if hit:
                    return hit
        for s, cur, steps, vars_ in list(pool):
            for name, cand in transforms(cur, related_vars(cur, vars_, region), ('commute', 'width', 'swap'), region):
                hit = visit(cand, steps + [name])
                if hit:
                    return hit
        pool.sort(key=lambda x: x[0])
        for s, cur, steps, vars_ in pool[:beam]:
            for name, cand in transforms(cur, related_vars(cur, vars_, region), region=region):
                hit = visit(cand, steps + [name])
                if hit:
                    return hit
    except Exhausted:
        log(f'  candidate budget ({budget}) exhausted')
    if pool:
        log(f'  best: {mp.fmt(pool[0][0])} ({" + ".join(pool[0][2])}), {len(seen)} candidates')
    return None, None


def tidy_changed(old, new):
    """tidy() applied only to the lines a rewrite changed."""
    import difflib
    a, b = old.split('\n'), new.split('\n')
    out = []
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        chunk = b[j1:j2]
        out.extend(chunk if tag == 'equal' else tidy('\n'.join(chunk)).split('\n'))
    return '\n'.join(out)


def good_text(check, text, base_warn):
    s, w = check(text)
    return s <= check.target and w is not None and w <= base_warn


def rewrite(text, scorer, compiler, registers, log=print, not_worse=False, budget=None):
    check = Checker(scorer, compiler)
    start, _ = check(text)
    if start[0] != 0 and not (not_worse and start[0] == 1):
        log(f'the candidate is not exact ({mp.fmt(start)}); nothing done (see --not-worse)')
        return text, []
    check.target = start
    check.cache.pop(text)
    start, base_warn = check(text)
    log(f'start {mp.fmt(start)}')
    done = []
    tried = set()
    while True:
        sites = mp.find_sites(text)
        pins = [s for s in sites if s['kind'] == 'pin' and (registers is None or s['register'] in registers)
                and (s['var'], s['register']) not in tried]
        if not pins:
            break
        pin = pins[0]
        tried.add((pin['var'], pin['register']))
        log(f'pin {pin["var"]} ({pin["register"]}, line {pin["line"]})')
        new, steps = try_pin(text, pin, sites, check, base_warn, log, budget=budget)
        if new is None:
            continue
        # the rewrite may make other scaffolding unnecessary
        tidied = tidy_changed(text, new)
        if tidied != new and good_text(check, tidied, base_warn):
            new = tidied
        new, _, final, s2, removed = mp.minimize(new, scorer, log=lambda *_: None)
        if final > check.target:
            continue
        check.target = final
        done.append({'var': pin['var'], 'register': pin['register'], 'line': pin['line'], 'steps': steps,
                     'also_removed': len(removed)})
        log(f'  -> replaced ({" + ".join(steps)}); minimize removed {len(removed)} more site(s)')
        text = new
    return text, done


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--rom')
    p.add_argument('--module', help='selected module name (arguments from the manifest)')
    p.add_argument('--undone', help='WIP candidate address (arguments from undone/index.json)')
    p.add_argument('--source', help='override the source file')
    p.add_argument('--out', help='write the result here')
    p.add_argument('--in-place', action='store_true', help='rewrite the source file')
    p.add_argument('--json', help='write a report')
    p.add_argument('--work', help='scratch directory')
    p.add_argument('--all-registers', action='store_true', help='also try pins to r4-r12')
    p.add_argument('--budget', type=int, help='at most this many candidates per pin')
    p.add_argument('--not-worse', action='store_true',
                   help='for a WIP candidate that is not exact: accept rewrites that do not make the score worse')
    p.add_argument('--compiler', default=str(ROOT / 'build/toolchain/agbcc'))
    p.add_argument('positional', nargs='*', help='SOURCE ADDRESS SIZE [-- quick_match args]')
    args, rest = p.parse_known_args()
    if args.module:
        source, address, size, extra = mp.module_args(args.module)
    elif args.undone:
        source, address, size, extra = mp.undone_args(args.undone, args.source)
    else:
        if len(args.positional) < 3:
            p.error('give --module, --undone or SOURCE ADDRESS SIZE')
        source, address, size = args.positional[0], args.positional[1], int(args.positional[2], 0)
        extra = args.positional[3:] + [r for r in rest if r != '--']
    source = args.source or source
    if not args.rom:
        p.error('--rom is required')
    if '--compiler' in extra:
        sys.exit('modules built with another compiler are not handled')
    path = ROOT / source if not Path(source).is_absolute() else Path(source)
    text = path.read_text()
    work = args.work or tempfile.mkdtemp(prefix='rewrite_pins_')
    scorer = mp.Scorer(args.rom, address, size, extra, path.suffix, work)
    registers = None if args.all_registers else SCRATCH
    result, done = rewrite(text, scorer, args.compiler, registers, not_worse=args.not_worse, budget=args.budget)
    report = {'source': source, 'address': address, 'size': size, 'replaced': done,
              'sites_before': len(mp.find_sites(text)), 'sites_after': len(mp.find_sites(result)),
              'compiles': scorer.calls}
    print(json.dumps(report, indent=1))
    if args.out:
        Path(args.out).write_text(result)
    if args.in_place and result != text:
        path.write_text(result)
    if args.json:
        Path(args.json).write_text(json.dumps(report, indent=1) + '\n')


if __name__ == '__main__':
    main()
