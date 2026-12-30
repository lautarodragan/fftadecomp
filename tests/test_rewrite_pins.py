"""Text transforms of tools/rewrite_pins.py and the local-alloc model of
tools/regalloc_explain.py (no compiler or ROM needed)."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import rewrite_pins as rp  # noqa: E402
import regalloc_explain as rx  # noqa: E402


class TransformTests(unittest.TestCase):
    def test_inline_single_definition(self):
        text = ('u32 f(u16 *p) {\n    u16 header;\n    u32 a, b;\n    header = *p;\n'
                '    a = header & 1;\n    b = header & 2;\n    return a + b;\n}\n')
        out = rp.t_inline(text, 'header')
        self.assertNotIn('header', out)
        self.assertIn('a = *p & 1;', out)
        self.assertIn('b = *p & 2;', out)

    def test_inline_refuses_two_definitions_and_address_taken(self):
        two = 'void f(void) {\n    u32 x = 1;\n    x = 2;\n    g(x);\n}\n'
        self.assertIsNone(rp.t_inline(two, 'x'))
        addr = 'void f(void) {\n    u32 x = 1;\n    g(&x);\n}\n'
        self.assertIsNone(rp.t_inline(addr, 'x'))
        increment = 'void f(void) {\n    u32 x = 1;\n    x++;\n    g(x);\n}\n'
        self.assertIsNone(rp.t_inline(increment, 'x'))

    def test_inline_parenthesizes_compound_expressions(self):
        text = 'u32 f(u32 a, u32 b) {\n    u32 s = a + b;\n    return s * 2;\n}\n'
        self.assertIn('return (a + b) * 2;', rp.t_inline(text, 's'))

    def test_merge_assignment_and_declaration(self):
        text = 'u32 f(u32 v) {\n    u32 r;\n    r = 512;\n    r |= v;\n    return r;\n}\n'
        self.assertIn('r = 512 | v;', rp.t_merge(text, 'r'))
        decl = 'u32 f(u32 v) {\n    u32 r = 512;\n    r |= v;\n    return r;\n}\n'
        self.assertIn('u32 r = 512 | v;', rp.t_merge(decl, 'r'))

    def test_commute_only_whole_binary_expressions(self):
        text = 'u32 f(u32 a, u32 b) {\n    u32 r;\n    r = a | b;\n    return r;\n}\n'
        self.assertIn('r = b | a;', rp.t_commute(text, 'r')[0])
        lower = 'u32 f(u32 a, u32 b, u32 c) {\n    u32 r;\n    r = a | b ? c : 0;\n    return r;\n}\n'
        self.assertEqual(rp.t_commute(lower, 'r'), [])
        unary = 'u32 f(u32 *a, u32 b) {\n    u32 r;\n    r = *a & b;\n    return r;\n}\n'
        self.assertIn('r = b & *a;', rp.t_commute(unary, 'r')[0])

    def test_width_variants(self):
        text = 'void f(void) {\n    u32 step = 708;\n    g(step);\n}\n'
        types = {rp.declaration(t, 'step')['type'] for t in rp.t_width(text, 'step')}
        self.assertEqual(types, {'s32', 'u16', 's16', 'u8', 's8'})

    def test_declarations_outside_the_function_are_ignored(self):
        text = ('typedef struct { u16 flags; } C;\nu32 f(C *c) {\n    u32 flags = c->flags;\n'
                '    return flags | 512;\n}\n')
        region = rp.Region('f')
        names = [n for n, _ in rp.transforms(text, ['flags'], ('inline',), region)]
        self.assertEqual(names, ['inline flags'])
        out = next(t for _, t in rp.transforms(text, ['flags'], ('inline',), region))
        self.assertIn('u16 flags;', out)
        self.assertIn('return c->flags | 512;', out)

    def test_tidy(self):
        self.assertEqual(rp.tidy('x = *((&list->count)); if ((a[2])) f((b));'),
                         'x = list->count; if (a[2]) f(b);')
        self.assertEqual(rp.tidy('y = ((u8 *)p)[1];'), 'y = ((u8 *)p)[1];')


def qty(n, birth, death, refs=2, phys=-1, sugg=(), block=0):
    return {'block': block, 'rank': 0, 'qty': n, 'regs': [100 + n], 'refs': refs, 'birth': birth,
            'death': death, 'size': 1, 'calls': 0, 'sugg': len(sugg), 'copy_sugg': 0, 'phys': phys,
            'copy_regs': [], 'sugg_regs': list(sugg)}


class LocalAllocModelTests(unittest.TestCase):
    def test_order_is_priority_then_quantity_number(self):
        long_life = qty(0, 2, 12, phys=1)
        short_life = qty(1, 4, 6, phys=0)
        tie = qty(2, 8, 10, phys=0)
        order = rx.local_order([long_life, short_life, tie])
        self.assertEqual([q['qty'] for q in order], [1, 2, 0])

    def test_replay_reproduces_and_predicts_a_reordering(self):
        block = [qty(0, 2, 12, phys=1), qty(1, 4, 6, phys=0)]
        blocked = rx.infer_blocked(block)
        self.assertEqual(rx.simulate(block, blocked), {0: 1, 1: 0})
        swapped = rx.simulate(block, blocked, [block[0], block[1]])
        self.assertEqual(swapped, {0: 0, 1: 1})

    def test_hard_register_conflicts_are_inferred(self):
        # r0 free of quantities but not taken: something outside the list held it
        block = [qty(0, 2, 6, phys=1)]
        self.assertEqual(rx.infer_blocked(block)[0], {0})
        self.assertEqual(rx.simulate(block, rx.infer_blocked(block)), {0: 1})

    def test_suggested_quantities_keep_their_register(self):
        block = [qty(0, 2, 6, phys=0, sugg=(0,)), qty(1, 2, 4, phys=1)]
        blocked = rx.infer_blocked(block)
        self.assertEqual(rx.simulate(block, blocked, [block[1], block[0]]), {0: 0, 1: 1})

    def test_need_to_beat(self):
        refs, life = rx.need_to_beat(qty(0, 0, 50, refs=6), 2400)
        self.assertEqual(refs, 7)
        self.assertEqual(life, 49)


if __name__ == '__main__':
    unittest.main()
