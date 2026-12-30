import csv
import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x08000000


def spans(rows):
    return [(r['id'], int(r['rom_offset']), int(r['original_bytes'])) for r in rows]


class FunctionCatalogueTests(unittest.TestCase):
    """data/functions.csv and data/functions.json describe the same rows; known code has a row."""

    @classmethod
    def setUpClass(cls):
        cls.rows = list(csv.DictReader(open(ROOT / 'data/functions.csv', newline='')))
        cls.json = json.loads((ROOT / 'data/functions.json').read_text())['functions']

    def test_identities_match_spans(self):
        for r in self.rows:
            offset, size = int(r['rom_offset']), int(r['original_bytes'])
            self.assertEqual(r['id'], f'US-{offset:08X}-{size:06X}')
            self.assertEqual(r['address'], f'0x{BASE + offset:08X}')
            self.assertEqual(r['end_address_exclusive'], f'0x{BASE + offset + size:08X}')

    def test_rows_sorted_and_disjoint(self):
        s = spans(self.rows)
        self.assertEqual(s, sorted(s, key=lambda x: x[1]))
        for (a, start, size), (b, nxt, _) in zip(s, s[1:]):
            self.assertLessEqual(start + size, nxt, f'{a} overlaps {b}')

    def test_json_mirrors_csv_spans(self):
        self.assertEqual(spans(self.rows), [(f['id'], f['rom_offset'], f['original_bytes']) for f in self.json])

    def test_known_code_candidates_have_rows(self):
        """undone/ candidates with a known_code field are real code: each needs a row of exactly its span."""
        by_span = {(int(r['rom_offset']), int(r['original_bytes'])): r for r in self.rows}
        undone = json.loads((ROOT / 'undone/index.json').read_text())
        for c in undone['candidates']:
            if c.get('known_code'):
                row = by_span.get((c['rom_offset'], c['original_bytes']))
                self.assertIsNotNone(row, c['address'])
                self.assertEqual(row['entry_kind'], 'declared_function', c['address'])


if __name__ == '__main__':
    unittest.main()
