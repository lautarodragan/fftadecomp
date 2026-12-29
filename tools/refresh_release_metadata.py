#!/usr/bin/env python3
"""Refresh release metadata after a verified integrated build of the current selection.

Run after `tools/build_completed.py` succeeded for exactly the modules in
`config/completed-build.json`. It rewrites the derived files only:

* data/completed-function-hashes.csv and data/completed-module-hashes.json
* data/completed-build-validation.json (build facts, input hashes, prior proof)
* config/source-layout.json rows (added/removed modules; existing rows kept)
* data/upstream-imports.json selection totals and its entries for imports with a
  local adaptation (data/upstream-imports.csv likewise)

then run `python3 tools/update_source_progress.py`. It never compiles and never
writes a ROM. Lanes that rebase onto each other re-run the integrated build and
this script instead of merging these files by hand.
"""
import argparse
import csv
import hashlib
import io
import json
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
BASE = 0x08000000
ADAPTED = 'upstream_import_with_local_adaptation'
RETAIL = '43fc8204c6dceee58828aebc7af0c72eb807e99f35ad641c8bb0a4fa8b6edc19'


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def git(*argv):
    return subprocess.run(['git', '-C', str(REPO), *argv], check=True, capture_output=True).stdout


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--input', required=True, type=Path, help='private retail ROM')
    p.add_argument('--build-report', required=True, type=Path)
    p.add_argument('--verified-date', required=True)
    p.add_argument('--jobs', type=int, default=2)
    p.add_argument('--cmp-passed', action='store_true')
    p.add_argument('--note', default='Complete final-path build of the master selection: every selected module '
                   'compiled with zero cache hits, each complete original range was compared, one image was '
                   'written and its on-disk hash verified.')
    args = p.parse_args()
    sys.path.insert(0, str(REPO / 'tools'))
    from build_source_hashes import set_hash

    reference = args.input.read_bytes()
    report = json.loads(args.build_report.read_text())
    if not (report.get('whole_image_identical') is True and report['final_file_verification']['verified'] is True
            and report['input_sha256'] == report['output_sha256'] == RETAIL == sha(reference)
            and report.get('module_cache_hits') == 0):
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
    hashes_path = REPO / 'data/completed-module-hashes.json'
    hashes = json.loads(hashes_path.read_text())
    hashes.update({'modules': rows, 'module_set_sha256': set_hash(rows), 'function_table_sha256': sha(table),
                   'function_range_count': len(lines) - 1})
    hashes_path.write_text(json.dumps(hashes, indent=2) + '\n')

    layout_path = REPO / 'config/source-layout.json'
    layout = json.loads(layout_path.read_text())
    old = {r['name']: r for r in layout['modules']}
    out = []
    for m in sorted(config['modules'], key=lambda m: m['offset']):
        row = old.get(m['name'])
        if row is None or row['source'] != m['source']:
            row = {'name': m['name'], 'entry': f'0x{BASE + m["offset"]:08X}', 'source': m['source'],
                   'domain': str(Path(m['source']).parent.relative_to('src')),
                   'basis': ('ownership_not_established' if m['source'].startswith('src/unknown/')
                             else 'caller_and_sibling_evidence'),
                   'previous_source': None, 'previous_source_sha256': None}
        out.append(row)
    layout['modules'] = out
    layout_path.write_text(json.dumps(layout, indent=2) + '\n')

    index = json.loads((REPO / 'src/completed-index.json').read_text())
    imports_path = REPO / 'data/upstream-imports.json'
    imports = json.loads(imports_path.read_text())
    imports['published_completed_original_bytes'] = sum(r['original_bytes'] for r in index['modules'])
    imports['published_completed_modules'] = len(index['modules'])
    # Modules imported with a local adaptation (pinned include paths, an
    # initializer read from its ROM constant, ...) carry their provenance in
    # the manifest; the attribution ledger is regenerated from it so every
    # imported range stays credited to upstream.
    sources = {r['name']: r for r in index['modules']}
    adapted = []
    for m in sorted(config['modules'], key=lambda m: m['offset']):
        if m.get('origin') != ADAPTED:
            continue
        adapted.append({'name': m['name'], 'entry': f'0x{BASE + m["offset"]:08X}', 'rom_offset': m['offset'],
                        'original_bytes': m['size'], 'kind': m['kind'], 'source': m['source'],
                        'source_sha256': sources[m['name']]['source_sha256'], 'origin': ADAPTED,
                        'upstream_repository': m['upstream_repository'], 'upstream_commit': m['upstream_commit'],
                        'upstream_source': m['upstream_source'], 'upstream_source_sha256': m.get('upstream_source_sha256'),
                        'validation': 'whole_range_and_final_image_verified', 'binary_sha256': m['binary_sha256'],
                        'local_adaptation': 'source_header_documented'})
    # A module compiled from several sources (an original object built as one
    # translation unit) credits each imported function separately through
    # its upstream_functions list; the entry names that function and module.
    for m in sorted(config['modules'], key=lambda m: m['offset']):
        for f in m.get('upstream_functions', []):
            adapted.append({'name': f['name'], 'module': m['name'], 'entry': f'0x{BASE + f["offset"]:08X}',
                            'rom_offset': f['offset'], 'original_bytes': f['size'], 'kind': m['kind'],
                            'source': m['source'], 'source_sha256': sources[m['name']]['source_sha256'],
                            'origin': ADAPTED, 'upstream_repository': f['upstream_repository'],
                            'upstream_commit': f['upstream_commit'], 'upstream_source': f['upstream_source'],
                            'upstream_source_sha256': f.get('upstream_source_sha256'),
                            'validation': 'whole_range_and_final_image_verified',
                            'binary_sha256': m['binary_sha256'], 'local_adaptation': 'source_header_documented'})
    # Entries of modules that no longer exist (merged into an object module) are dropped.
    entries = [e for e in imports['entries'] if e.get('origin') != ADAPTED and e['name'] in sources] + adapted
    entries.sort(key=lambda e: e['rom_offset'])
    imports['entries'] = entries
    imports['total_attributed_import_functions'] = len(entries)
    imports['total_attributed_import_original_bytes'] = sum(e['original_bytes'] for e in entries)
    imports['adapted_import_functions'] = len(adapted)
    imports['adapted_import_original_bytes'] = sum(e['original_bytes'] for e in adapted)
    imports_path.write_text(json.dumps(imports, indent=2) + '\n')
    csv_path = REPO / 'data/upstream-imports.csv'
    with csv_path.open(newline='') as f:
        reader = csv.DictReader(f)
        fields = reader.fieldnames
        live = {e['entry'] for e in entries if e.get('origin') != ADAPTED}
        rows = [r for r in reader if r['origin'] != ADAPTED and r['entry'] in live]
    rows += [{k: e.get(k) or '' for k in fields} for e in adapted]
    rows.sort(key=lambda r: int(r['entry'], 16))
    out = io.StringIO()
    writer = csv.DictWriter(out, fieldnames=fields, lineterminator='\n')
    writer.writeheader()
    writer.writerows(rows)
    csv_path.write_text(out.getvalue())

    validation_path = REPO / 'data/completed-build-validation.json'
    prior_bytes = git('show', 'HEAD:data/completed-build-validation.json')
    prior = json.loads(prior_bytes)
    validation = dict(prior)
    validation.update({k: report[k] for k in ('schema', 'input_sha256', 'output_sha256', 'whole_image_identical',
                                              'rom_bytes', 'compiled_original_bytes', 'retained_original_bytes',
                                              'compiler_starts', 'module_cache_hits', 'elapsed_seconds', 'scope',
                                              'final_file_verification')})
    tracked = list(prior['published_input_hashes'])
    agbcc_revision = subprocess.run(['git', '-C', str(REPO / 'vendor/agbcc'), 'rev-parse', 'HEAD'], check=True,
                                    capture_output=True, text=True).stdout.strip()
    validation.update({
        'compilation_driver_sha256': sha((REPO / 'tools/build_completed.py').read_bytes()),
        'validation_note': args.note,
        'verified_date': args.verified_date,
        'source_module_count': len(config['modules']),
        'independent_cmp_passed': bool(args.cmp_passed),
        'published_input_hashes': {name: sha((REPO / name).read_bytes()) for name in tracked},
        'toolchain': {'agbcc_revision': agbcc_revision,
                      'compiler_sha256': sha((REPO / 'build/toolchain/agbcc').read_bytes()),
                      **({'old_compiler_sha256': sha((REPO / 'build/toolchain/old_agbcc').read_bytes())}
                         if any(m.get('compiler') == 'old_agbcc' for m in config['modules']) else {})},
        'build_jobs': args.jobs,
        'prior_complete_validation': {'commit': git('rev-parse', 'HEAD').decode().strip(),
                                      'path': 'data/completed-build-validation.json',
                                      'sha256': sha(prior_bytes),
                                      'source_module_count': prior['source_module_count'],
                                      'compiled_original_bytes': prior['compiled_original_bytes']},
    })
    validation_path.write_text(json.dumps(validation, indent=2) + '\n')
    print(f'metadata refreshed for {len(config["modules"])} modules, '
          f'{report["compiled_original_bytes"]} compiled bytes; now run tools/update_source_progress.py')


if __name__ == '__main__':
    main()
