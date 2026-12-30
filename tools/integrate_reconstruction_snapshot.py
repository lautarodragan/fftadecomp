#!/usr/bin/env python3
"""One-time migration: fold the December 3 reconstruction snapshot into the completed build.

Inputs (as committed at 278238b): reconstruction/source-index.json, its promoted
sources/headers, and its symbol maps/supplements under reconstruction/asm and
reconstruction/config. The published release pair (config/completed-build.json,
src/completed-index.json and src/ at --published-ref) is the fallback source of
verified modules.

Steps:

``promote``
    Replace the published src/ C files and include/ headers with the snapshot's
    (reconstruction/src -> src, reconstruction/include -> include) and drop the
    published asm/interfaces bindings, which ``integrate`` regenerates per module.

``integrate``
    For every snapshot module, compile the promoted source with the pinned
    profile (the published entry's configuration where the span is unchanged,
    otherwise ``-O2 -mthumb-interwork``), collect the object's undefined symbols
    and bind each one, in order, from the module's own snapshot supplement/map,
    its published supplement, the shared asm/external_thumb_symbols.s, the
    snapshot's shared maps, reconstruction/symbols.json and finally the address
    encoded in ``func_/data_XXXXXXXX`` names. Bindings are written as
    non-emitting ``.global``/``.set``/``.thumb_set`` lines to
    asm/interfaces/<address>.s. The module is then rebuilt from its final paths
    and accepted only if its complete original range is identical (at most 3
    trailing alignment bytes are trimmed and recorded), its linked entries are
    declared, and its source mix is valid. If the snapshot source fails but the
    published module covers the same span, the published source, supplement and
    entry are restored and rechecked. Nothing falls back to reference bytes:
    a module that is still nonexact is left out of the selection and listed in
    the report for undone/.

``metadata``
    From one verified ``build_completed.py`` report, regenerate the module and
    function hash tables, the source-layout ownership table, the build
    validation record, the known-code extensions of the catalogue and the
    upstream-import accounting. Then run tools/update_source_progress.py.

``extensions``
    Regenerate only the catalogue's known-code extensions (verified_code_extensions)
    from undone/index.json: the spans of snapshot_nonexact candidates and of
    candidates with a ``known_code`` evidence field (verified original code
    outside the historical catalogue). Run it whenever such a candidate is added
    or leaves undone/; tests/test_known_code_extensions.py checks the result.

Binding values are fixed original addresses of code or data outside the
module; a binding inside the module's own range is refused. The ROM, work dir
and report must be outside the checkout.
"""
import argparse, collections, csv, glob, hashlib, json, re, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
RETAIL = '43fc8204c6dceee58828aebc7af0c72eb807e99f35ad641c8bb0a4fa8b6edc19'
BASE = 0x08000000
NAME_ADDRESS = re.compile(r'(func|data|RetailCall|Call|sub)_?(?:0x)?([0-9A-Fa-f]{8})$')
SET_LINE = re.compile(r'\s*\.(thumb_set|set)\s+(\w+)\s*,\s*(0x[0-9a-fA-F]+|\d+)\s*$')
MIXED_COMPONENT_BY_DIR = {
    'battle': 'battle', 'missions': 'missions', 'story': 'story', 'jobs': 'jobs',
    'abilities': 'abilities', 'items': 'items', 'inventory': 'items', 'menus': 'menus',
    'menu': 'menus', 'ui': 'menus', 'audio': 'audio', 'graphics': 'graphics',
    'saves': 'saves', 'system': 'system', 'platform': 'system', 'engine': 'system',
    'runtime': 'system', 'link': 'system', 'text': 'menus', 'world': 'graphics',
    'worldmap': 'graphics', 'events': 'story', 'libraries': 'system', 'unknown': 'system',
}
# Hand-written libgcc lib1funcs routines (_call_via_r0, __divsi3, __modsi3, __udivsi3, __umodsi3).
COMPILER_RUNTIME_ASSEMBLY = {0x142244, 0x1426B8, 0x142950, 0x142AB0, 0x142B28}
DATA_DIRECTIVE = re.compile(r'\s*\.(word|4byte|long|int|short|hword|2byte|byte|align|balign|space|skip|ascii|asciz|fill)\b')


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def git_show(ref, path):
    return subprocess.run(['git', '-C', str(REPO), 'show', f'{ref}:{path}'],
                          check=True, capture_output=True).stdout


def git_files(ref, prefix):
    out = subprocess.run(['git', '-C', str(REPO), 'ls-tree', '-r', '--name-only', ref, prefix],
                         check=True, capture_output=True, text=True).stdout
    return [line for line in out.splitlines() if line]


def promote(args):
    src, inc = REPO / 'src', REPO / 'include'
    for path in src.rglob('*.c'):
        path.unlink()
    shutil.rmtree(inc)
    for path in (REPO / 'asm/interfaces').glob('*.s'):
        path.unlink()
    shutil.copytree(REPO / 'reconstruction/src', src, dirs_exist_ok=True)
    shutil.copytree(REPO / 'reconstruction/include', inc)
    # The snapshot redirected ffta.h to an out-of-tree vendor copy; the in-tree attributed
    # import has the same body as that original (SHA-256 0c7e3625...5f73).
    (inc / 'ffta.h').write_text(
        '/* Upstream import redirect. The attributed copy below has the same body as\n'
        ' * shubshub/fftadecomp include/ffta.h (SHA-256 0c7e3625...5f73) plus its notice. */\n'
        '#include "abi/upstream/shubshub/ffta.h"\n')
    for directory in sorted(src.rglob('*'), reverse=True):
        if directory.is_dir() and not any(directory.iterdir()):
            directory.rmdir()
    print('promoted reconstruction/src and reconstruction/include')


def parse_set_file(path):
    out = {}
    for line in Path(path).read_text().splitlines():
        m = SET_LINE.match(line)
        if m:
            out[m.group(2)] = (m.group(1), int(m.group(3), 0))
    return out


def parse_map(path):
    return {n: ('thumb_set' if v['kind'] == 'thumb' else 'set', v['address'])
            for n, v in json.loads(Path(path).read_text())['symbols'].items()}


class Resolver:
    def __init__(self, snapshot, published_ref):
        self.shared = parse_set_file(REPO / 'asm/external_thumb_symbols.s')
        text = (REPO / 'asm/external_thumb_symbols.s').read_text()
        self.omittable = set(re.findall(r'^\.ifndef OMIT_(\w+)', text, re.M))
        self.mode = {int(r['address'], 16): r['mode'] for r in csv.DictReader(open(REPO / 'data/functions.csv'))}
        self.named = collections.defaultdict(set)
        for address, v in json.loads((REPO / 'reconstruction/symbols.json').read_text()).items():
            for n in ([v['symbol']] if v['symbol'] else []) + v['existing_names']:
                self.named[n].add((int(address, 16), v['kind']))
        by_offset = {m['rom_offset']: m for m in snapshot}
        by_name = {m['name'].lower() + '-symbolized': m['rom_offset'] for m in snapshot}
        referenced = set()
        self.local = collections.defaultdict(list)   # offset -> [binding dicts], highest priority first
        for m in snapshot:
            o = m['rom_offset']
            for key, parser in (('external_symbol_supplement', parse_set_file), ('external_symbol_map', parse_map)):
                if key in m:
                    referenced.add(str(REPO / m[key]))
                    self.local[o].append(parser(REPO / m[key]))
        self.pool = {}
        files = glob.glob(str(REPO / 'reconstruction/asm/**/*.s'), recursive=True) + \
            glob.glob(str(REPO / 'reconstruction/asm/**/*.json'), recursive=True) + \
            glob.glob(str(REPO / 'reconstruction/config/**/*.json'), recursive=True)
        for f in sorted(files):
            if f in referenced:
                continue
            parsed = parse_set_file(f) if f.endswith('.s') else parse_map(f)
            stem = Path(f).stem
            hit = None
            for candidate in re.findall(r'([0-9a-fA-F]{8})', stem):
                value = int(candidate, 16)
                for o in (value - BASE, value):
                    if o in by_offset:
                        hit = o
                        break
                if hit is not None:
                    break
            if hit is None and stem.lower() in by_name:
                hit = by_name[stem.lower()]
            if hit is not None:
                self.local[hit].append(parsed)
            else:
                for n, v in parsed.items():
                    self.pool.setdefault(n, v)
        values = collections.defaultdict(set)
        for tables in self.local.values():
            for table in tables:
                for n, v in table.items():
                    values[n].add(v)
        # A name bound by other snapshot modules to one single address.
        self.unique_local = {n: next(iter(v)) for n, v in values.items() if len(v) == 1}
        self.published_supplement = {}
        for path in git_files(published_ref, 'asm/interfaces'):
            m = re.search(r'([0-9a-f]{8})\.s$', path)
            if m:
                lines = git_show(published_ref, path).decode()
                out = {}
                for line in lines.splitlines():
                    mm = SET_LINE.match(line)
                    if mm:
                        out[mm.group(2)] = (mm.group(1), int(mm.group(3), 0))
                self.published_supplement[int(m.group(1), 16) - BASE] = out

    def lookup(self, n, offset):
        for table in self.local.get(offset, []):
            if n in table:
                return table[n], 'snapshot-module'
        if n in self.published_supplement.get(offset, {}):
            return self.published_supplement[offset][n], 'published-module'
        if n in self.shared:
            return self.shared[n], 'shared'
        if n in self.pool:
            return self.pool[n], 'snapshot-shared'
        if n in self.unique_local:
            return self.unique_local[n], 'snapshot-other-module'
        s = self.named.get(n)
        if s and len({a for a, _ in s}) == 1:
            a, kind = next(iter(s))
            origin = 'symbols.json'
        else:
            m = NAME_ADDRESS.match(n)
            if not m:
                return None, None
            a, kind = int(m.group(2), 16), ('data' if m.group(1) == 'data' else 'func')
            origin = 'address-name'
        if kind == 'data' or a & 1 or self.mode.get(a) == 'arm':
            return ('set', a), origin
        return ('thumb_set', a | 1), origin


def nm(path, *flags):
    out = subprocess.run(['arm-none-eabi-nm', *flags, str(path)], capture_output=True, text=True, check=True).stdout
    return [line.split() for line in out.splitlines() if line.strip()]


def mark_asm(preprocessed):
    """Prefix every inline asm template with an assembler comment line (measurement only)."""
    # Statements follow ';', '{', '}' or a label; asm labels and register variables follow ')' or a name.
    return re.sub(r'([;{}:]\s*)(__asm__|asm)(\s+(?:__volatile__|volatile))?\s*\(\s*"',
                  r'\1\2\3 ("@@INLINE_ASM\\n', preprocessed)


def measure_mixed(module, work):
    """Return (instruction_bytes, inline_assembly_bytes) of the compiled module."""
    import build_rom
    source = REPO / module['source']
    flags = module.get('compiler_flags', ['-O2', '-mthumb-interwork'])
    pre = [f for f in flags if f.startswith(('-D', '-U'))]
    i = work / 'measure.i'
    s = work / 'measure.s'
    subprocess.run([*build_rom.c_preprocessor_command(module, source), '-o', str(i)], check=True, capture_output=True)
    i.write_text(mark_asm(i.read_text()))
    subprocess.run([str(REPO / 'build/toolchain/agbcc'), *[f for f in flags if f not in pre], str(i), '-o', str(s)],
                   check=True, capture_output=True)
    listing = subprocess.run(['arm-none-eabi-as', '-mcpu=arm7tdmi', '-mthumb-interwork', '-al', str(s), '-o', str(work / 'measure.o')],
                             check=True, capture_output=True, text=True).stdout
    total = inline = 0
    in_asm = False
    for line in listing.splitlines():
        m = re.match(r'\s*\d+\s+([0-9a-f]{4})\s+((?:[0-9A-F]{2})+)\s*(.*)$', line)
        if '@@INLINE_ASM' in line:
            in_asm = True
            continue
        if re.match(r'\s*\d+\s+(?:[0-9a-f]{4}\s+)?\s*\.code\s+16', line):
            in_asm = False
            continue
        if not m:
            # continuation lines of multi-byte data carry no new instructions
            continue
        size = len(m.group(2)) // 2
        if DATA_DIRECTIVE.match(m.group(3)):
            continue
        total += size
        if in_asm:
            inline += size
    return total, inline


def refresh_upstream_imports(ROOT, REF):
    """Recount attributed upstream imports from the integrated source index."""
    import io
    old = json.loads((ROOT / 'data/upstream-imports.json').read_text())
    old_entries = {e['rom_offset']: e for e in old['entries']}
    index = json.loads((ROOT / 'src/completed-index.json').read_text())
    hashes = {r['name']: r['sha256'] for r in json.loads((ROOT / 'data/completed-module-hashes.json').read_text())['modules']}
    prior_paths = {m['rom_offset']: m['source'] for m in json.loads(subprocess.check_output(
        ['git', '-C', str(ROOT), 'show', f'{REF}:src/completed-index.json']))['modules']}
    entries = []
    for r in index['modules']:
        if r.get('origin') != 'upstream_import':
            continue
        e = {'name': r['name'], 'entry': r['entry'], 'rom_offset': r['rom_offset'], 'original_bytes': r['original_bytes'],
             'kind': r['kind'], 'source': r['source'], 'source_sha256': r['source_sha256']}
        for k in ('origin', 'upstream_repository', 'upstream_commit', 'upstream_source', 'upstream_source_sha256'):
            if k in r:
                e[k] = r[k]
        e['validation'] = 'whole_range_and_final_image_verified'
        e['binary_sha256'] = hashes[r['name']]
        raw = (ROOT / r['source']).read_bytes()
        if e.get('upstream_commit') == old['latest_import_commit']:
            body = raw.split(b' */\n', 1)[1] if b' */\n' in raw else raw
            if not (raw.startswith(b'/* Imported from https://github.com/shubshub/fftadecomp\n')
                    and sha(body) == e.get('upstream_source_sha256')):
                prior = prior_paths.get(r['rom_offset'])
                e['source_layout_adaptation'] = {
                    'schema': 'reconstruction-snapshot-refactor-v1',
                    'prior_commit': subprocess.check_output(['git', '-C', str(ROOT), 'rev-parse', REF], text=True).strip(),
                    'prior_source': prior,
                    'prior_source_sha256': sha(subprocess.check_output(['git', '-C', str(ROOT), 'show', f'{REF}:{prior}'])) if prior else None,
                    'prior_upstream_body_sha256': e['upstream_source_sha256'],
                    'current_source_sha256': r['source_sha256'],
                    'current_body_sha256': sha(body),
                    'binary_sha256': e['binary_sha256'],
                    'adaptation': 'December 3 reconstruction snapshot refactor (names, shared headers, symbol '
                                  'bindings). The source body differs from upstream; the complete original range '
                                  'and the integrated final image were verified identical.'}
        entries.append(e)
    old.update({
        'as_of': '2026-12-29',
        'scope': 'Integrated completed-source build. Distinct original spans. Separate from daily native ledger receipt statistics.',
        'new_import_functions': 0, 'new_import_original_bytes': 0,
        'total_attributed_import_functions': len(entries),
        'total_attributed_import_original_bytes': sum(e['original_bytes'] for e in entries),
        'published_completed_original_bytes': sum(r['original_bytes'] for r in index['modules']),
        'published_completed_modules': len(index['modules']),
        'whole_image_verified': True,
        'entries': entries,
        'publication_note': 'December 3 reconstruction snapshot folded into the master selection; attributed upstream '
                            'imports are counted from the integrated source index. No new upstream fetch.',
    })
    (ROOT / 'data/upstream-imports.json').write_text(json.dumps(old, indent=2) + '\n')
    fields = ['entry', 'original_bytes', 'origin', 'upstream_repository', 'upstream_commit', 'upstream_source', 'source',
              'upstream_source_sha256', 'source_sha256', 'validation', 'local_adaptation']
    out = io.StringIO()
    w = csv.DictWriter(out, fieldnames=fields, lineterminator='\n')
    w.writeheader()
    for e in entries:
        w.writerow({**{k: e.get(k, '') for k in fields if k != 'local_adaptation'},
                    'local_adaptation': e.get('source_layout_adaptation', {}).get('schema', '')})
    (ROOT / 'data/upstream-imports.csv').write_text(out.getvalue())


KNOWN_CODE_NOTE = (
    'Original code ranges in undone/index.json that are not exact in the integrated build: December 3 '
    'reconstruction snapshot modules (status snapshot_nonexact) and candidates whose original span is verified '
    'code outside the historical catalogue (a known_code evidence field). They stay in the known-code '
    'denominator; no source credit. Generated by tools/integrate_reconstruction_snapshot.py extensions.')


def known_code_extensions(undone):
    """Original ranges of undone/ candidates that are known code without source credit."""
    return sorted([c['rom_offset'], c['rom_offset'] + c['original_bytes']] for c in undone['candidates']
                  if c.get('status') == 'snapshot_nonexact' or c.get('known_code'))


def write_known_code_extensions():
    """Regenerate the catalogue's verified_code_extensions from undone/index.json."""
    path = REPO / 'data/original-code-catalogue.json'
    catalogue = json.loads(path.read_text())
    undone = json.loads((REPO / 'undone/index.json').read_text())
    catalogue['verified_code_extensions'] = known_code_extensions(undone)
    catalogue['verified_code_extensions_note'] = KNOWN_CODE_NOTE
    path.write_text(json.dumps(catalogue, indent=2) + '\n')


def metadata(args):
    """Refresh the release metadata from one verified integrated build report."""
    sys.path.insert(0, str(REPO / 'tools'))
    from build_source_hashes import set_hash
    reference = args.input.read_bytes()
    report = json.loads(args.build_report.read_text())
    if not (report.get('whole_image_identical') is True and report['final_file_verification']['verified'] is True
            and report['input_sha256'] == report['output_sha256'] == RETAIL == sha(reference)):
        raise SystemExit('build report does not prove the retail image')
    config = json.loads((REPO / 'config/completed-build.json').read_text())
    if {(r['name'], r['rom_offset'], r['original_bytes']) for r in report['modules']} != \
            {(m['name'], m['offset'], m['size']) for m in config['modules']}:
        raise SystemExit('build report does not cover the current selection')
    rows = sorted(({'name': r['name'], 'rom_offset': r['rom_offset'], 'original_bytes': r['original_bytes'],
                    'sha256': r['sha256']} for r in report['modules']), key=lambda r: r['rom_offset'])
    lines = ['id,address,original_bytes,sha256,kind,module,name']
    for m in sorted(config['modules'], key=lambda m: m['offset']):
        for f in m.get('functions') or [{'name': m['name'], 'offset': m['offset'], 'size': m['size']}]:
            lines.append(','.join([f'US-{f["offset"]:08X}-{f["size"]:06X}', f'0x{BASE + f["offset"]:08X}', str(f['size']),
                                   sha(reference[f['offset']:f['offset'] + f['size']]),
                                   'data' if f['name'].startswith('Compiler') else 'function', m['name'], f['name']]))
    table = ('\n'.join(lines) + '\n').encode()
    (REPO / 'data/completed-function-hashes.csv').write_bytes(table)
    hashes = {'schema': 'completed-module-sha256-v1', 'retail_sha256': RETAIL, 'modules': rows,
              'module_set_sha256': set_hash(rows), 'function_table_sha256': sha(table),
              'function_range_count': len(lines) - 1,
              'provenance': 'Regenerated from the integrated build that folded the December 3 reconstruction '
                            'snapshot into the master selection.'}
    (REPO / 'data/completed-module-hashes.json').write_text(json.dumps(hashes, indent=2) + '\n')

    # Ownership table: one row per selected module at its final path.
    layout = json.loads(git_show(args.published_ref, 'config/source-layout.json'))
    old = {r['entry'].upper(): r for r in layout['modules']}
    snapshot = {m['rom_offset']: m for m in json.loads((REPO / 'reconstruction/source-index.json').read_text())['modules']}
    published_rows = {r['rom_offset']: r for r in json.loads(git_show(args.published_ref, 'src/completed-index.json'))['modules']}
    ref = subprocess.run(['git', '-C', str(REPO), 'rev-parse', args.published_ref], check=True,
                         capture_output=True, text=True).stdout.strip()
    out = []
    for m in sorted(config['modules'], key=lambda m: m['offset']):
        entry = f'0x{BASE + m["offset"]:08X}'
        previous = old.get(entry.upper().replace('0X', '0X'))
        snap = snapshot.get(m['offset'])
        pub = published_rows.get(m['offset'])
        if pub and pub['source'] == m['source'] and pub['source_sha256'] == sha((REPO / m['source']).read_bytes()):
            prior = m['source']
        else:
            prior = snap['source']
        row = {'name': m['name'], 'entry': entry, 'source': m['source'],
               'domain': str(Path(m['source']).parent.relative_to('src')),
               'basis': (previous['basis'] if previous and previous['source'] == m['source'] else
                         'ownership_not_established' if m['source'].startswith('src/unknown/') else
                         'reconstruction_snapshot_layout'),
               'previous_source': prior,
               'previous_source_sha256': sha(git_show(ref, prior))}
        out.append(row)
    layout['modules'] = out
    layout['previous_source_commit'] = ref
    (REPO / 'config/source-layout.json').write_text(json.dumps(layout, indent=2) + '\n')

    proof = json.loads(git_show(args.published_ref, 'data/completed-build-validation.json'))
    tracked = ['src/completed-index.json', 'config/completed-build.json', 'tools/build_rom.py', 'tools/build_completed.py',
               'tools/verify_completed_rom.py', 'data/completed-module-hashes.json', 'data/completed-function-hashes.csv',
               'config/source-layout.json']
    compiler = REPO / 'build/toolchain/agbcc'
    agbcc_revision = subprocess.run(['git', '-C', str(REPO / 'vendor/agbcc'), 'rev-parse', 'HEAD'], check=True,
                                    capture_output=True, text=True).stdout.strip()
    validation = {k: report[k] for k in ('schema', 'input_sha256', 'output_sha256', 'whole_image_identical', 'rom_bytes',
                                         'compiled_original_bytes', 'retained_original_bytes', 'compiler_starts',
                                         'module_cache_hits', 'elapsed_seconds', 'scope', 'final_file_verification')}
    validation.update({
        'compilation_driver_sha256': sha((REPO / 'tools/build_completed.py').read_bytes()),
        'validation_note': 'Complete final-path build of the master selection after folding the December 3 '
                           'reconstruction snapshot: every selected module compiled with zero cache hits, each '
                           'complete original range was compared, one image was written and its on-disk hash verified.',
        'verified_date': args.verified_date,
        'source_module_count': len(config['modules']),
        'independent_cmp_passed': bool(args.cmp_passed),
        'published_input_hashes': {name: sha((REPO / name).read_bytes()) for name in tracked},
        'historical_contribution': proof['historical_contribution'],
        'historical_contribution_note': proof['historical_contribution_note'],
        'toolchain': {'agbcc_revision': agbcc_revision, 'compiler_sha256': sha(compiler.read_bytes())},
        'build_jobs': args.jobs,
        'prior_complete_validation': {'commit': ref, 'path': 'data/completed-build-validation.json',
                                      'sha256': sha(git_show(ref, 'data/completed-build-validation.json')),
                                      'source_module_count': proof['source_module_count'],
                                      'compiled_original_bytes': proof['compiled_original_bytes']},
    })
    (REPO / 'data/completed-build-validation.json').write_text(json.dumps(validation, indent=2) + '\n')
    write_known_code_extensions()
    refresh_upstream_imports(REPO, args.published_ref)
    print('metadata refreshed; now run tools/update_source_progress.py')


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest='command', required=True)
    sub.add_parser('promote')
    sub.add_parser('extensions', help='regenerate only the catalogue known-code extensions')
    r = sub.add_parser('metadata')
    r.add_argument('--input', required=True, type=Path)
    r.add_argument('--build-report', required=True, type=Path)
    r.add_argument('--published-ref', default='278238bc')
    r.add_argument('--verified-date', required=True)
    r.add_argument('--jobs', type=int, default=2)
    r.add_argument('--cmp-passed', action='store_true')
    q = sub.add_parser('integrate')
    q.add_argument('--input', required=True, type=Path, help='private retail US ROM')
    q.add_argument('--work-dir', required=True, type=Path)
    q.add_argument('--report', required=True, type=Path)
    q.add_argument('--published-ref', default='278238bc')
    q.add_argument('--jobs', type=int, default=2, choices=(1, 2, 3, 4))
    q.add_argument('--only', help='comma-separated hex addresses (diagnostics; does not write the manifest)')
    args = p.parse_args()
    if args.command == 'promote':
        return promote(args)
    if args.command == 'metadata':
        return metadata(args)
    if args.command == 'extensions':
        return write_known_code_extensions()
    for path in (args.input, args.work_dir, args.report):
        if path.resolve().is_relative_to(REPO):
            p.error('ROM, work dir and report must be outside the checkout')
    reference = args.input.read_bytes()
    if sha(reference) != RETAIL:
        p.error('wrong ROM: expected the original US AFXE image')
    sys.path.insert(0, str(REPO / 'tools'))
    import build_rom

    def run(argv):
        r = subprocess.run(argv, capture_output=True, text=True)
        if r.returncode:
            raise RuntimeError((r.stderr or r.stdout).strip()[-2000:])
    build_rom.run = run

    snapshot = json.loads((REPO / 'reconstruction/source-index.json').read_text())['modules']
    published_cfg = json.loads(git_show(args.published_ref, 'config/completed-build.json'))
    published = {m['offset']: m for m in published_cfg['modules']}
    published_index = {r['rom_offset']: r for r in json.loads(git_show(args.published_ref, 'src/completed-index.json'))['modules']}
    resolver = Resolver(snapshot, args.published_ref)
    only = None
    if args.only:
        only = {int(a, 16) - BASE for a in args.only.split(',')}
        snapshot = [m for m in snapshot if m['rom_offset'] in only]
    args.work_dir.mkdir(parents=True, exist_ok=True)
    tmp = Path(tempfile.mkdtemp(dir=args.work_dir))

    def final_path(m):
        return m['source'].removeprefix('reconstruction/')

    def compare(m, data):
        target = reference[m['offset']:m['offset'] + m['size']]
        if data == target:
            return 0
        extra = len(data) - len(target)
        if 0 < extra <= 3 and data[:len(target)] == target:
            return extra
        n = min(len(data), len(target))
        diff = [i for i in range(n) if data[i] != target[i]]
        raise ValueError(f'mismatch: generated {len(data)}/{len(target)} bytes, {len(diff)} differ'
                         + (f', first at +{diff[0]:#x}' if diff else ''))

    def derive_functions(m, elf):
        lo, hi = BASE + m['offset'], BASE + m['offset'] + m['size']
        seen = {}
        for fields in nm(elf, '-n'):
            if len(fields) == 3 and fields[1] in 'Tt' and fields[2] != '.gcc2_compiled.':
                a = int(fields[0], 16)
                if lo <= a < hi and a not in seen:
                    seen[a] = fields[2]
        starts = sorted(seen)
        if not starts or starts[0] != lo:
            raise ValueError('no code symbol at the module entry')
        out = []
        for k, a in enumerate(starts):
            row = {'name': seen[a], 'offset': a - BASE, 'size': (starts[k + 1] if k + 1 < len(starts) else hi) - a}
            if seen[a].startswith('Compiler'):
                # 'Compiler*' entry names are reserved for literal/padding records.
                row = {**row, 'name': seen[a][len('Compiler'):], 'link_symbol': seen[a]}
            out.append(row)
        return out

    def select_unit(m, snapshot_name):
        """For a multi-function source that refuses to build without a selection, choose the
        #if/#elif defined(X) branch that defines this module's entry."""
        text = (REPO / m['source']).read_text()
        if not re.search(r'^\s*#\s*error\s+Select', text, re.M):
            return
        if any(f.startswith('-D') for f in m.get('compiler_flags', [])):
            return
        parts = re.split(r'^\s*#\s*(?:el)?if\s+defined\s*\(\s*(\w+)\s*\)\s*$', text, flags=re.M)
        names = {m['name'], snapshot_name} | {f['name'] for f in m.get('functions', [])}
        hits = [parts[k] for k in range(1, len(parts), 2)
                if any(re.search(r'\b' + re.escape(n) + r'\s*\([^;]*\)\s*\{', parts[k + 1]) for n in names)]
        if len(hits) == 1:
            m['compiler_flags'] = [*m.get('compiler_flags', ['-O2', '-mthumb-interwork']), '-D' + hits[0]]

    def bindings_for(m, obj, origin_offset):
        undefined = [f[-1] for f in nm(obj, '-u')]
        defined = {f[-1] for f in nm(obj, '-g', '--defined-only')}
        lines, missing, origins, overrides = {}, [], {}, set()
        for n in undefined:
            v, origin = resolver.lookup(n, origin_offset)
            if v is None:
                missing.append(n)
                continue
            target = v[1] & ~1
            if m['offset'] <= target - BASE < m['offset'] + m['size']:
                raise ValueError(f'binding {n} points inside the module ({target:#x})')
            lines[n] = v
            origins[n] = origin
            if n in resolver.shared and resolver.shared[n] != v:
                overrides.add(n)
        if missing:
            raise ValueError('unresolved symbols: ' + ', '.join(sorted(missing)))
        excludes = (defined & set(resolver.shared)) | overrides
        if excludes <= resolver.omittable:
            body = {n: v for n, v in lines.items() if n not in resolver.shared or n in overrides}
            return body, True, sorted(excludes), origins
        return lines, False, [], origins

    def write_supplement(path, body):
        out = ['.syntax unified', '.thumb']
        for n in sorted(body):
            kind, value = body[n]
            out += [f'.global {n}', f'.{kind} {n}, {value:#010x}']
        path.write_text('\n'.join(out) + '\n')

    def build(m, work):
        build_rom.validate_source_mix(m)
        data = build_rom.compile_module(m, work, BASE, None, reference)
        return data

    def attempt_snapshot(r):
        o, address = r['rom_offset'], BASE + r['rom_offset']
        if o in published and published[o]['size'] == r['original_bytes']:
            m = json.loads(json.dumps(published[o]))
            origin = 'published-entry'
        else:
            m = {'name': r['name'], 'kind': r['kind'], 'offset': o, 'size': r['original_bytes'],
                 'compiler_flags': ['-O2', '-mthumb-interwork']}
            origin = 'derived'
        # Module identities are stable: an unchanged published span keeps its published module name.
        m['kind'], m['source'] = r['kind'], final_path(r)
        if origin == 'derived':
            m['name'] = r['name']
        for key in ('external_symbol_supplement', 'external_exclude_symbols', 'trailing_alignment_bytes',
                    'binary_sha256', 'validation'):
            m.pop(key, None)
        if m['kind'] == 'c':
            for key in ('inline_assembly_bytes', 'component', 'assembly_ratio_exception'):
                m.pop(key, None)
        for key in ('origin', 'upstream_repository', 'upstream_commit', 'upstream_source', 'upstream_source_sha256',
                    'vendor_repository', 'vendor_revision', 'runtime_address'):
            if key in r:
                m[key] = r[key]
        return m, origin

    def finish(m, work, supplement_body, ext, excludes):
        sup_path = f'asm/interfaces/{BASE + m["offset"]:08x}.s'
        m['external_symbols'] = ext
        if excludes:
            m['external_exclude_symbols'] = excludes
        if supplement_body:
            write_supplement(REPO / sup_path, supplement_body)
            m['external_symbol_supplement'] = sup_path
        if m['kind'] == 'mixed':
            total, inline = measure_mixed(m, work)
            m['instructions_bytes'], m['inline_assembly_bytes'] = total, inline
        if m['kind'] == 'mixed' and m['inline_assembly_bytes'] == 0:
            # Only register-variable bindings or asm labels: pure C for the build's source-mix rule.
            m['kind'] = 'c'
            for key in ('inline_assembly_bytes', 'component', 'assembly_ratio_exception'):
                m.pop(key, None)
        if m['kind'] == 'mixed':
            if m.get('component') not in build_rom.MIXED_COMPONENTS:
                m['component'] = MIXED_COMPONENT_BY_DIR.get(m['source'].split('/')[1], 'system')
            if inline * 10 > total and '/bios/' in m['source']:
                m['component'] = 'system'
                m['assembly_ratio_exception'] = {
                    'class': 'system_kernel',
                    'reason': 'BIOS SWI call wrapper: the swi instruction has no C equivalent; argument setup and return are C.'}
            elif inline * 10 > total and m['offset'] in COMPILER_RUNTIME_ASSEMBLY:
                m['component'] = 'system'
                m['assembly_ratio_exception'] = {
                    'class': 'low_level_engine',
                    'reason': 'libgcc lib1funcs routine (call-via veneer or integer division) whose original is '
                              'hand-written assembly with a nonstandard return path; loops and bounds are C where possible.'}
            elif inline * 10 > total and m['source'].startswith('src/audio/') and m['offset'] >= 0x144000:
                m['component'] = 'audio'
                m['assembly_ratio_exception'] = {
                    'class': 'audio',
                    'reason': 'Sound-driver command handler with the driver-private call/return ABI '
                              '(return address kept in a scratch register around a stream-read helper that preserves R0/R1/IP); '
                              'only that call/return sequence is inline assembly.'}
        data = build(m, work)
        trail = compare(m, data)
        if trail:
            m['trailing_alignment_bytes'] = trail
        try:
            if 'functions' not in m:
                raise ValueError
            build_rom.validate_function_ranges(m, m['size'])
            build_rom.check_linked_function_entries(m, work, BASE)
        except (ValueError, SystemExit):
            m['functions'] = derive_functions(m, work / (m['name'] + '.elf'))
            build_rom.validate_function_ranges(m, m['size'])
            build_rom.check_linked_function_entries(m, work, BASE)
        m['binary_sha256'] = sha(reference[m['offset']:m['offset'] + m['size']])
        return m

    # Individually attributed contributions keep their published, verified source (the snapshot
    # replaced most of them with other imports of the same span).
    keep_published = {o for o, row in published_index.items() if row.get('contributor')}

    def process(r):
        o = r['rom_offset']
        row = {'name': r['name'], 'address': f'0x{BASE + o:08X}', 'rom_offset': o,
               'original_bytes': r['original_bytes'], 'kind': r['kind'], 'source': final_path(r)}
        m, origin = attempt_snapshot(r)
        row['config_origin'] = origin
        if o in keep_published and published[o]['size'] == r['original_bytes']:
            row.update(status='failed', snapshot_error='attributed published contribution is kept')
            return row
        select_unit(m, r['name'])
        work = tmp / (r['name'] + '.1')
        work.mkdir()
        obj = work / (m['name'] + '.o')
        try:
            try:
                build_rom.compile_module(m, work, BASE, None, reference)
            except (Exception, SystemExit):
                if not obj.exists():
                    raise
            body, ext, excludes, origins = bindings_for(m, obj, o)
            work2 = tmp / (r['name'] + '.2')
            work2.mkdir()
            finish(m, work2, body, ext, excludes)
            if m['kind'] == 'mixed':
                row['mixed'] = {k: m.get(k) for k in ('instructions_bytes', 'inline_assembly_bytes', 'component', 'assembly_ratio_exception')}
            row.update(status='exact', representation='snapshot', module=m,
                       binding_origins=collections.Counter(origins.values()))
            return row
        except (Exception, SystemExit) as error:
            row['snapshot_error'] = str(error)[-600:]
        row['status'] = 'failed'
        return row

    with ThreadPoolExecutor(args.jobs) as pool:
        rows = list(pool.map(process, snapshot))

    # Published fallback: restore the verified published source/supplement for failed snapshot modules
    # whose span is unchanged, unless another accepted module now uses that path with other content.
    used = {row['module']['source'] for row in rows if row['status'] == 'exact'}
    restored_headers = []
    for path in git_files(args.published_ref, 'include'):
        if not (REPO / path).exists():
            (REPO / path).parent.mkdir(parents=True, exist_ok=True)
            (REPO / path).write_bytes(git_show(args.published_ref, path))
            restored_headers.append(path)
    for row in rows:
        o = row['rom_offset']
        if row['status'] == 'exact' or o not in published or published[o]['size'] != row['original_bytes']:
            continue
        pm = json.loads(json.dumps(published[o]))
        old_source = git_show(args.published_ref, pm['source'])
        dest = REPO / pm['source']
        if pm['source'] in used and dest.read_bytes() != old_source:
            row['published_error'] = 'published source path is used by another accepted module'
            continue
        restored = []
        if not dest.exists() or dest.read_bytes() != old_source:
            previous = dest.read_bytes() if dest.exists() else None
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_bytes(old_source)
            restored.append((dest, previous))
        sup = pm.get('external_symbol_supplement')
        if sup:
            (REPO / sup).write_bytes(git_show(args.published_ref, sup))
        work = tmp / (row['name'] + '.published')
        work.mkdir()
        try:
            if build(pm, work) != reference[o:o + pm['size']]:
                raise ValueError('published module is no longer exact')
            build_rom.check_linked_function_entries(pm, work, BASE)
            row.update(status='exact', representation='published', module=pm, source=pm['source'])
            used.add(pm['source'])
        except (Exception, SystemExit) as error:
            row['published_error'] = str(error)[-600:]
            for path, previous in restored:
                if previous is None:
                    path.unlink()
                else:
                    path.write_bytes(previous)
            if sup:
                (REPO / sup).unlink(missing_ok=True)
    needed = set()
    for row in rows:
        if row.get('representation') == 'published':
            deps = subprocess.run(['clang', '-M', '-x', 'c', '-nostdinc', '-I', str(REPO / 'include'),
                                   str(REPO / row['module']['source'])], capture_output=True, text=True, check=True).stdout
            needed |= {str(Path(d).resolve().relative_to(REPO)) for d in deps.replace('\\\n', ' ').split()[1:]}
    for path in restored_headers:
        if path not in needed:
            (REPO / path).unlink()
    shutil.rmtree(tmp, ignore_errors=True)
    rows.sort(key=lambda row: row['rom_offset'])

    accepted = [row for row in rows if row['status'] == 'exact']
    failed = [row for row in rows if row['status'] != 'exact']
    # Snapshot sources that no accepted module uses any more (superseded by a kept published source).
    accepted_paths = {row['module']['source'] for row in accepted}
    failed_paths = {row['source'] for row in failed}
    superseded = sorted(str(p.relative_to(REPO)) for p in (REPO / 'src').rglob('*.c')
                        if str(p.relative_to(REPO)) not in accepted_paths | failed_paths)
    if only is None:
        for path in superseded:
            (REPO / path).unlink()
    # Global name consistency: one address per bound name across all accepted supplements.
    bound = collections.defaultdict(set)
    for row in accepted:
        sup = row['module'].get('external_symbol_supplement')
        if sup:
            for n, v in parse_set_file(REPO / sup).items():
                bound[n].add(v[1])
    conflicts = {n: sorted(hex(a) for a in v) for n, v in bound.items() if len(v) > 1}
    for row in failed:
        sup = REPO / f'asm/interfaces/{BASE + row["rom_offset"]:08x}.s'
        if sup.exists() and not any(r['module'].get('external_symbol_supplement') == str(sup.relative_to(REPO)) for r in accepted):
            sup.unlink()

    totals = collections.Counter()
    for row in rows:
        key = row['status'] + ('/' + row['representation'] if row['status'] == 'exact' else '')
        totals[key + ':modules'] += 1
        totals[key + ':bytes'] += row['original_bytes']
    report = {'schema': 'reconstruction-snapshot-integration-v1', 'totals': dict(sorted(totals.items())),
              'binding_name_conflicts': conflicts, 'superseded_snapshot_sources': superseded,
              'failed': [{k: v for k, v in row.items() if k != 'module'} for row in failed],
              'accepted': [{k: v for k, v in row.items() if k != 'module'} for row in accepted]}
    args.report.write_text(json.dumps(report, indent=1, default=dict) + '\n')
    print(json.dumps(report['totals'], indent=1))
    print('binding name conflicts:', len(conflicts))
    if only is not None:
        return

    # Nonexact snapshot modules leave the selection; their unchanged source is archived in undone/.
    undone = json.loads((REPO / 'undone/index.json').read_text())
    known = {c['rom_offset'] for c in undone['candidates']}
    accepted_sources = {row['module']['source'] for row in accepted}
    archived = {}
    for row in failed:
        if row['rom_offset'] in known:
            continue
        source = row['source']
        if source not in archived:
            archived[source] = f'undone/{BASE + row["rom_offset"]:08X}.c'
            if (REPO / archived[source]).exists():
                archived[source] = f'undone/{BASE + row["rom_offset"]:08X}-snapshot.c'
            raw = (REPO / source).read_bytes()
            (REPO / archived[source]).write_bytes(raw)
            if source not in accepted_sources:
                (REPO / source).unlink()
        error = row.get('snapshot_error', '')
        if 'mismatch' in error:
            note = 'Snapshot source is nonexact: ' + error
        elif '.rodata' in error:
            note = ('Snapshot source emits a .rodata section outside the module span; the constant must be '
                    'declared at its original address instead of defined locally. ' + error)
        elif 'exceeds 10%' in error:
            note = 'Inline assembly exceeds 10% of the instruction bytes and no documented exception applies.'
        elif '__make_fp' in error or '__make_dp' in error:
            note = ('libgcc fp-bit wrapper: compiles the whole fp-bit-base.c; needs per-routine L_* selection and the '
                    'documented old agbcc variant, which the pinned build profile does not provide.')
        elif 'sa2-sdk' in error:
            note = ('SA2 SDK agb_flash wrapper: needs a pinned vendor/sa2-sdk (SAT-R/sa2 393357f) with its include '
                    'tree and per-function selection; not available to the build.')
        else:
            note = error
        undone['candidates'].append({
            'address': row['address'], 'rom_offset': row['rom_offset'], 'original_bytes': row['original_bytes'],
            'module': row['name'], 'source': archived[source],
            'source_sha256': sha((REPO / archived[source]).read_bytes()),
            'status': 'snapshot_nonexact', 'snapshot_source': 'reconstruction/' + source,
            'note': note[:600]})
    undone['candidates'].sort(key=lambda c: c['rom_offset'])
    (REPO / 'undone/index.json').write_text(json.dumps(undone, indent=2) + '\n')

    modules = [row['module'] for row in accepted]
    names = collections.Counter(m['name'] for m in modules)
    if max(names.values()) > 1:
        raise SystemExit('duplicate module names: ' + ', '.join(n for n, c in names.items() if c > 1))
    config = {k: v for k, v in published_cfg.items() if k != 'modules'}
    config['modules'] = modules
    (REPO / 'config/completed-build.json').write_text(json.dumps(config, indent=2) + '\n')
    snap = {r['rom_offset']: r for r in json.loads((REPO / 'reconstruction/source-index.json').read_text())['modules']}
    index_rows = []
    for m in modules:
        row = {'name': m['name'], 'entry': f'0x{BASE + m["offset"]:08X}', 'rom_offset': m['offset'],
               'original_bytes': m['size'], 'kind': m['kind'], 'source': m['source'],
               'source_sha256': sha((REPO / m['source']).read_bytes())}
        old = published_index.get(m['offset'])
        if old and old['original_bytes'] == m['size']:
            row.update({k: v for k, v in old.items() if k not in row and k not in ('validation', 'binary_sha256')})
        for key in ('origin', 'upstream_repository', 'upstream_commit', 'upstream_source', 'upstream_source_sha256',
                    'vendor_repository', 'vendor_revision', 'runtime_address'):
            if key in m:
                row[key] = m[key]
        index_rows.append(row)
    files = sorted({str(p.relative_to(REPO)) for p in (REPO / 'src').rglob('*') if p.is_file()
                    and p.name not in ('README.md', 'completed-index.json')} |
                   {str(p.relative_to(REPO)) for p in (REPO / 'include').rglob('*') if p.is_file()} |
                   {str(p.relative_to(REPO)) for p in (REPO / 'asm').rglob('*.s')} | {'config/symbols.ld'})
    index = json.loads(git_show(args.published_ref, 'src/completed-index.json'))
    index['modules'] = index_rows
    index['files'] = [{'path': f, 'sha256': sha((REPO / f).read_bytes())} for f in files]
    (REPO / 'src/completed-index.json').write_text(json.dumps(index, indent=2) + '\n')


if __name__ == '__main__':
    main()
