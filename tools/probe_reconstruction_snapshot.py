#!/usr/bin/env python3
"""Diagnostic probe: compile every reconstruction/ snapshot module and compare its range.

The December 3 snapshot (reconstruction/source-index.json) ships sources, headers
and symbol maps but no build manifest. This probe derives one per module so the
snapshot can be measured against a private retail ROM before it is integrated:

* modules whose offset/size match config/completed-build.json reuse that entry
  (with the reconstruction source path); others get the pinned normal profile
  ``-O2 -mthumb-interwork`` and the shared external symbol file;
* unresolved link symbols are bound with non-emitting ``.set``/``.thumb_set``
  supplements, taken in order from the module's reconstruction symbol map,
  asm/external_thumb_symbols.s, shared reconstruction maps, reconstruction/symbols.json
  and finally the address encoded in ``func_/data_/RetailCall_XXXXXXXX`` names;
* a module whose output equals retail followed by at most 3 extra bytes is
  reported as ``exact_trailing_alignment`` (the manifest's trailing_alignment_bytes).

This is NOT an integration and NOT acceptance: it writes no ROM, uses an overlay
copy of the checkout in --work-dir (headers from reconstruction/include), and
its JSON report is a work list for the real integration through
tools/build_completed.py. Keep the work dir and report outside the checkout.
"""
import argparse, collections, csv, glob, json, re, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
NAME_ADDRESS = re.compile(r'(func|data|RetailCall|Call|sub)_?(?:0x)?([0-9A-Fa-f]{8})$')


def make_overlay(work):
    root = work / 'root'
    if root.exists():
        shutil.rmtree(root)
    shutil.copytree(REPO, root, ignore=shutil.ignore_patterns('.git', 'build'), symlinks=False)
    shutil.rmtree(root / 'include')
    shutil.copytree(REPO / 'reconstruction/include', root / 'include')
    # Some snapshot sources include ../../../vendor/agbcc/... relative to reconstruction/src.
    shutil.copytree(REPO / 'vendor/agbcc/libgcc', root / 'reconstruction/vendor/agbcc/libgcc')
    (root / 'build/toolchain').mkdir(parents=True)
    shutil.copy2(REPO / 'build/toolchain/agbcc', root / 'build/toolchain/agbcc')
    return root


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--input', required=True, type=Path, help='private retail US ROM')
    p.add_argument('--work-dir', required=True, type=Path, help='scratch directory outside the checkout')
    p.add_argument('--report', required=True, type=Path, help='JSON report path outside the checkout')
    p.add_argument('--jobs', type=int, default=4)
    args = p.parse_args()
    for path in (args.input, args.work_dir, args.report):
        if path.resolve().is_relative_to(REPO):
            p.error('ROM, work dir and report must be outside the checkout')
    if not (REPO / 'build/toolchain/agbcc').is_file():
        p.error('run tools/bootstrap.py first')
    reference = args.input.read_bytes()
    sys.path.insert(0, str(REPO / 'tools'))
    import hashlib
    if hashlib.sha256(reference).hexdigest() != '43fc8204c6dceee58828aebc7af0c72eb807e99f35ad641c8bb0a4fa8b6edc19':
        p.error('wrong ROM: expected the original US AFXE image')
    args.work_dir.mkdir(parents=True, exist_ok=True)
    root = make_overlay(args.work_dir.resolve())
    import build_rom
    build_rom.ROOT = root
    build_rom.BUILD_ROOT = root / 'build'
    build_rom.run = lambda argv: subprocess.run(argv, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

    old = {m['offset']: m for m in json.loads((root / 'config/completed-build.json').read_text())['modules']}
    modules = json.loads((root / 'reconstruction/source-index.json').read_text())['modules']
    shared = {}
    for line in (root / 'asm/external_thumb_symbols.s').read_text().splitlines():
        m = re.match(r'\s*\.(thumb_set|set)\s+(\w+)\s*,\s*(0x[0-9a-fA-F]+)', line)
        if m:
            shared[m.group(2)] = (m.group(1), int(m.group(3), 16))
    mode = {int(r['address'], 16): r['mode'] for r in csv.DictReader(open(root / 'data/functions.csv'))}
    named = collections.defaultdict(set)
    for address, v in json.loads((root / 'reconstruction/symbols.json').read_text()).items():
        for n in ([v['symbol']] if v['symbol'] else []) + v['existing_names']:
            named[n].add((int(address, 16), v['kind']))
    maps, pool = {}, {}
    by_name = {m['name'].lower() + '-symbolized': m['rom_offset'] for m in modules}
    for f in glob.glob(str(root / 'reconstruction/config/external-symbol-maps/*.json')) + \
             glob.glob(str(root / 'reconstruction/config/external-symbols/*/*.json')):
        stem = Path(f).stem
        symbols = json.loads(Path(f).read_text())['symbols']
        m = re.search(r'([0-9a-fA-F]{8})$', stem)
        if m:
            maps.setdefault(int(m.group(1), 16) - 0x08000000, {}).update(symbols)
        elif stem.lower() in by_name:
            maps.setdefault(by_name[stem.lower()], {}).update(symbols)
        else:
            pool.update(symbols)

    def as_directive(v):
        return ('thumb_set' if v['kind'] == 'thumb' else 'set', v['address'])

    def resolve(n, local):
        if n in local:
            return as_directive(local[n])
        if n in shared:
            return shared[n]
        if n in pool:
            return as_directive(pool[n])
        s = named.get(n)
        if s and len({a for a, _ in s}) == 1:
            a, kind = next(iter(s))
        else:
            m = NAME_ADDRESS.match(n)
            if not m:
                return None
            a, kind = int(m.group(2), 16), 'data' if m.group(1) == 'data' else 'func'
        if kind == 'data' or a & 1 or mode.get(a) == 'arm':
            return ('set', a)
        return ('thumb_set', a | 1)

    gen = root / 'build/generated-supplements'
    gen.mkdir(parents=True, exist_ok=True)
    tmp = Path(tempfile.mkdtemp(dir=root / 'build'))

    def nm(obj, flag):
        out = subprocess.run(['arm-none-eabi-nm', flag, str(obj)], capture_output=True, text=True).stdout
        return [line.split()[-1] for line in out.splitlines() if line.strip()]

    def compare(m, work):
        data = build_rom.compile_module(m, work, 0x08000000, None, reference)
        target = reference[m['offset']:m['offset'] + m['size']]
        if data == target:
            return {'status': 'exact'}
        if len(data) > len(target) and data[:len(target)] == target and len(data) - len(target) <= 3:
            return {'status': 'exact_trailing_alignment', 'trailing_alignment_bytes': len(data) - len(target)}
        n = min(len(data), len(target))
        diff = [i for i in range(n) if data[i] != target[i]]
        return {'status': 'mismatch', 'generated_bytes': len(data), 'differing_bytes': len(diff),
                'first_difference': diff[0] if diff else n}

    def probe(r):
        o = r['rom_offset']
        address = f'{0x08000000 + o:08x}'
        if o in old and old[o]['size'] == r['original_bytes']:
            m, origin = dict(old[o]), 'completed-build'
            m['source'] = r['source']
        else:
            m, origin = {'name': r['name'], 'kind': r['kind'], 'offset': o, 'size': r['original_bytes'],
                         'source': r['source'], 'compiler_flags': ['-O2', '-mthumb-interwork'],
                         'external_symbols': True}, 'derived'
        for path in (f'reconstruction/asm/interfaces/{address}.s',
                     f'reconstruction/asm/upstream_symbols_{address.upper()}.s'):
            if (root / path).is_file():
                m['external_symbol_supplement'] = path
        row = {'name': r['name'], 'rom_offset': o, 'original_bytes': r['original_bytes'], 'kind': r['kind'],
               'source': r['source'], 'config_origin': origin, 'generated_symbols': False}
        work = tmp / m['name']
        work.mkdir()
        try:
            row.update(compare(m, work))
            return row
        except BaseException:
            pass
        obj = work / (m['name'] + '.o')
        if not obj.exists():
            row['status'] = 'compile_error'
            return row
        undefined = nm(obj, '-u')
        defined = set(nm(obj, '-g')) - set(undefined)
        local = maps.get(o, {})
        lines = ['.syntax unified', '.thumb']
        if m.get('external_symbol_supplement'):
            lines += [l.strip() for l in (root / m['external_symbol_supplement']).read_text().splitlines()
                      if l.strip().startswith(('.global', '.set', '.thumb_set'))]
        have = {mm.group(1) for l in lines for mm in [re.match(r'\.(?:thumb_)?set\s+(\w+)', l)] if mm}
        missing = []
        for n in undefined:
            if n in have or (n in shared and n not in local and m.get('external_symbols', True)):
                continue
            v = resolve(n, local)
            if v is None:
                missing.append(n)
                continue
            lines += [f'.global {n}', f'.{v[0]} {n}, {v[1]:#x}']
        if missing:
            row.update(status='unresolved_symbols', unresolved=missing)
            return row
        supplement = gen / (m['name'] + '.s')
        supplement.write_text('\n'.join(lines) + '\n')
        m['external_symbol_supplement'] = str(supplement.relative_to(root))
        m['external_symbols'] = True
        m['external_exclude_symbols'] = sorted(set(m.get('external_exclude_symbols', []))
                                               | {d for d in defined if d in shared}
                                               | {n for n in undefined if n in shared and n in local})
        row['generated_symbols'] = True
        work2 = tmp / (m['name'] + '.retry')
        work2.mkdir()
        try:
            row.update(compare(m, work2))
        except BaseException:
            row['status'] = 'link_error'
        return row

    with ThreadPoolExecutor(args.jobs) as pool_:
        rows = sorted(pool_.map(probe, modules), key=lambda row: row['rom_offset'])
    shutil.rmtree(tmp, ignore_errors=True)
    totals = collections.defaultdict(lambda: [0, 0])
    for row in rows:
        totals[row['status']][0] += 1
        totals[row['status']][1] += row['original_bytes']
    report = {'schema': 'reconstruction-snapshot-probe-v1', 'scope': 'Diagnostic per-module range comparison; not integration or acceptance.',
              'modules': len(rows), 'totals': {k: {'modules': v[0], 'original_bytes': v[1]} for k, v in sorted(totals.items())},
              'rows': rows}
    args.report.write_text(json.dumps(report, indent=1) + '\n')
    print(json.dumps(report['totals'], indent=1))


if __name__ == '__main__':
    main()
