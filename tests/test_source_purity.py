import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import source_purity


class SourcePurityTests(unittest.TestCase):
    def test_generated_split_is_current(self):
        for name, text in source_purity.outputs().items():
            self.assertEqual((ROOT / name).read_text(), text, f'{name} is stale: run tools/source_purity.py')

    def test_site_classes(self):
        cases = {
            'void f(void) asm("g");': (0, 0, 0),
            'extern u8 table[] __asm__("data_1");': (0, 0, 0),
            '#define A(x) do { x; } while (0)\nvoid f(void)\n    asm("g");': (0, 0, 0),
            'asm(".set a,1\\n.thumb_set b,a\\n");': (0, 0, 0),
            '__asm__(".align 2, 0");': (0, 0, 0),
            '/* asm("nop"); */ int x; // asm("nop");': (0, 0, 0),
            'void f(void) { register u32 x asm("r4") = 1; }': (1, 0, 0),
            'void f(void) { register void (*p)(u32, u32) __asm__("r2"); }': (1, 0, 0),
            'void f(void) { asm("" : "+r"(x)); }': (0, 1, 0),
            'void f(void) { if (x) asm volatile("" ::: "r2"); }': (0, 1, 0),
            'void f(void) { asm(".Lkeep:"); }': (0, 1, 0),
            'void f(void) { asm volatile("swi 10"); }': (0, 0, 1),
            'void f(void) { asm("lsl %0, %0, #24\\n\\t" "lsr %0, %0, #24" : "+l"(x)); }': (0, 0, 1),
            'void f(void) { asm(TEMPLATE : "+l"(x)); }': (0, 0, 1),
            'asm(".hword 0x4770");': (0, 0, 1),
        }
        for text, expected in cases.items():
            self.assertEqual(source_purity.asm_sites(text), expected, text)


if __name__ == '__main__':
    unittest.main()
