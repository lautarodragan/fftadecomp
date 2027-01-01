import struct
import sys
import unittest
from pathlib import Path
from unittest import mock

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import case_diff  # noqa: E402

BASE = 0x08001000


def image(code, words):
    """A fake switch function: `code` is [(offset, text)], `words` {offset: value}.

    Returns (data, listing) where listing is what objdump would print; the
    data words also appear as (junk) instructions, as in a real dump."""
    size = max([o + 2 for o, _ in code] + [o + 4 for o in words])
    data = bytearray(size)
    for off, value in words.items():
        struct.pack_into('<I', data, off, value)
    listing = [(BASE + o, t) for o, t in code]
    for off in words:
        listing += [(BASE + off, 'movs r0, r0'), (BASE + off + 2, 'movs r0, r0')]
    return bytes(data), sorted(listing)


def function(case1_body, case0_target=24):
    # +0 lsls; +2 ldr r1, [pc, #4] reads the word at ((2 + 4) & ~3) + 4 = +8
    # (the table address, +12); +4 adds; +6 mov pc. The table has three
    # entries: case 0 -> +24, case 1 -> +32, case 2 -> +24 (shared with 0).
    code = [(0, 'lsls r0, r0, #2'), (2, 'ldr r1, [pc, #4]'), (4, 'adds r0, r0, r1'),
            (6, 'mov pc, r0'), (24, 'movs r0, #1'), (26, 'bl 0x8001100'),
            (30, 'bx lr')]
    code += [(32 + 2 * i, t) for i, t in enumerate(case1_body)]
    words = {8: BASE + 12, 12: BASE + case0_target, 16: BASE + 32, 20: BASE + 24}
    return image(code, words)


def compare(original, candidate):
    (od, ol), (cd, cl) = original, candidate

    def fake(data, address):
        return ol if data == od else cl

    with mock.patch.object(case_diff, 'objdump', side_effect=fake):
        return case_diff.compare(od, cd, BASE)


class CaseDiffTests(unittest.TestCase):
    def test_table_is_found_through_the_pc_load(self):
        data, listing = function(['bx lr'])
        tables = case_diff.find_tables(data, BASE, listing)
        self.assertEqual(tables, [(BASE + 12, [BASE + 24, BASE + 32, BASE + 24])])

    def test_identical_functions_have_no_differences(self):
        f = function(['movs r0, #2', 'bx lr'])
        rows, _, _ = compare(f, f)
        self.assertEqual([r[0] for r in rows], [-1, 0, 1, 2])
        self.assertEqual([r[3] for r in rows], [0, 0, 0, 0])

    def test_difference_is_charged_to_its_case_and_shared_targets_once(self):
        rows, _, _ = compare(function(['movs r0, #2', 'bx lr']),
                             function(['movs r0, #3', 'adds r0, #1', 'bx lr']))
        by_case = {r[0]: r for r in rows}
        self.assertEqual(by_case[1][3], 2)
        self.assertEqual(by_case[0][3], 0)
        self.assertEqual(by_case[2][4], 0)  # case 2 shares case 0's target
        self.assertEqual(by_case[1][1], (BASE + 32, 4))
        self.assertEqual(by_case[1][2], (BASE + 32, 6))

    def test_pool_offsets_and_addresses_are_masked(self):
        self.assertEqual(case_diff.normalize('ldr r0, [pc, #40]'), case_diff.normalize('ldr r0, [pc, #12]'))
        self.assertEqual(case_diff.normalize('bl 0x80b7c0e'), 'bl ADDR')

    def test_side_by_side_marks_only_differing_rows(self):
        lines = case_diff.side_by_side(['a', 'b', 'c'], ['a', 'x', 'c'], context=0)
        self.assertEqual(len([l for l in lines if ' | ' in l]), 1)


if __name__ == '__main__':
    unittest.main()
