import json
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import integrate_reconstruction_snapshot as snapshot


class KnownCodeExtensionTests(unittest.TestCase):
    def test_catalogue_extensions_match_undone(self):
        """verified_code_extensions is generated; rerun `integrate_reconstruction_snapshot.py extensions`."""
        catalogue = json.loads((ROOT / 'data/original-code-catalogue.json').read_text())
        undone = json.loads((ROOT / 'undone/index.json').read_text())
        self.assertEqual(catalogue['verified_code_extensions'], snapshot.known_code_extensions(undone))
        self.assertEqual(catalogue['verified_code_extensions_note'], snapshot.KNOWN_CODE_NOTE)

    def test_selection_rules(self):
        undone = {'candidates': [
            {'rom_offset': 16, 'original_bytes': 8, 'status': 'snapshot_nonexact'},
            {'rom_offset': 0, 'original_bytes': 4, 'status': 'unmatched_candidate', 'known_code': 'evidence'},
            {'rom_offset': 32, 'original_bytes': 4, 'status': 'unmatched_candidate'},
            {'rom_offset': 48, 'original_bytes': 4, 'status': 'unmatched_candidate', 'known_code': ''},
        ]}
        self.assertEqual(snapshot.known_code_extensions(undone), [[0, 4], [16, 24]])


if __name__ == '__main__':
    unittest.main()
