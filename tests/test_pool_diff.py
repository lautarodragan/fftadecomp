import struct
import sys
import unittest
from pathlib import Path
from unittest import mock

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import pool_diff  # noqa: E402

BASE = 0x08001000


def image(insns, words):
    """A fake function: `insns` is [(offset, text)], `words` {offset: value}.

    Returns (data, stream) where stream is what objdump would print. The pool
    words also appear as (junk) instructions, as they do in a real dump."""
    size = max([o + 2 for o, _ in insns] + [o + 4 for o in words])
    data = bytearray(size)
    for off, value in words.items():
        struct.pack_into('<I', data, off, value)
    listing = [(BASE + o, t) for o, t in insns]
    for off in words:
        listing += [(BASE + off, 'movs r0, r0'), (BASE + off + 2, 'movs r0, r0')]
    return bytes(data), sorted(listing)


def analyse(insns, words):
    data, listing = image(insns, words)
    with mock.patch.object(pool_diff, 'objdump', return_value=listing):
        return pool_diff.analyse(data, BASE)


class AnalyseTests(unittest.TestCase):
    def test_pool_load_is_resolved_and_derived_values_are_kept(self):
        # ldr r3, [pc, #4] at +0 reads the word at ((0 + 4) & ~3) + 4 = +8.
        out = analyse([(0, 'ldr r3, [pc, #4]'), (2, 'adds r0, r5, r3'), (4, 'subs r3, #144'),
                       (6, 'bx lr')], {8: 0x2d48})
        self.assertEqual(out['constants'], [0x2d48, 0x2cb8])
        self.assertEqual(out['stream'][0][1], 'ldr r3, =0x00002d48')
        self.assertNotIn(BASE + 8, [a for a, _ in out['stream']])

    def test_frame_offsets_are_not_constants(self):
        out = analyse([(0, 'ldr r2, [pc, #4]'), (2, 'add r2, sp'), (4, 'ldr r0, [r2, #0]'),
                       (6, 'bx lr')], {8: 0x524})
        self.assertEqual(out['constants'], [])

    def test_fields_calls_and_immediates(self):
        out = analyse([(0, 'ldrh r1, [r0, #12]'), (2, 'str r1, [sp, #4]'), (4, 'bl 0x8141540'),
                       (8, 'movs r0, #104'), (10, 'cmp r0, #13'), (12, 'bx lr')], {})
        self.assertEqual(out['fields'], [('ldrh', 12)])
        self.assertEqual(out['calls'], [0x08141540])
        self.assertEqual(out['immediates'], [('movs', 104), ('cmp', 13)])

    def test_known_values_do_not_cross_branch_targets(self):
        out = analyse([(0, 'movs r1, #1'), (2, 'beq.n 0x8001006'), (4, 'movs r1, #2'),
                       (6, 'lsls r1, r1, #9'), (8, 'bx lr')], {})
        self.assertEqual(out['constants'], [])


class DifferencesTests(unittest.TestCase):
    def test_sets_then_counts(self):
        only_a, only_b, counts = pool_diff.differences([1, 2, 2, 5], [2, 3, 5, 5])
        self.assertEqual((only_a, only_b), ([1], [3]))
        self.assertEqual(counts, [(2, 2, 1), (5, 1, 2)])

    def test_derive(self):
        self.assertEqual(pool_diff.derive('negs r0, r1', {'r1': 33}) & 0xffffffff, 0xffffffdf)
        self.assertEqual(pool_diff.derive('lsls r0, r0, #17', {'r0': 128}), 1 << 24)
        self.assertIsNone(pool_diff.derive('adds r0, r0, r1', {'r0': 1, 'r1': 2}))


if __name__ == '__main__':
    unittest.main()
