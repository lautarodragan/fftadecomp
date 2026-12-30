import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import minimize_pins  # noqa: E402

SOURCE = """\
register int global_pin asm("r8");

int f(int a, int b)
{
    register int x asm("r4") = a;
    register int y asm("r5");
    register int sw asm("r0") = b;
    int c;
    /* register int commented asm("r6"); asm("" : "+r"(x)); */
    asm("" : "+r"(x));
    __asm__ volatile ("" : : "r"(a), "r"(b));
    asm("" : "=l"(c) : "0"(b));
    asm("" : "=r"(c) : "r"(b));
    asm volatile("swi 6" : "+r"(sw));
    y = x + c;
    return y;
}
"""


class FindSitesTests(unittest.TestCase):
    def setUp(self):
        self.sites = minimize_pins.find_sites(SOURCE)

    def test_kinds_and_skips(self):
        found = [(s["kind"], s["var"]) for s in self.sites]
        self.assertEqual(found, [("pin", "x"), ("pin", "y"), ("barrier", "x"), ("barrier", "a,b"),
                                 ("copy", "b,c")])

    def test_file_scope_comment_and_asm_operand_pins_are_kept(self):
        texts = " ".join(s["text"] for s in self.sites)
        self.assertNotIn("global_pin", texts)
        self.assertNotIn("commented", texts)
        self.assertNotIn("sw", [s["var"] for s in self.sites])

    def test_removal_is_plain_c(self):
        out = minimize_pins.apply(SOURCE, self.sites, {s["id"] for s in self.sites})
        self.assertIn("    int x = a;\n", out)
        self.assertIn("    int y;\n", out)
        self.assertIn("    c = b;\n", out)
        self.assertNotIn('asm("" : "+r"(x));\n    __asm__', out)
        self.assertIn('asm("" : "=r"(c) : "r"(b));', out)  # not a copy: kept
        self.assertIn('register int sw asm("r0")', out)
        self.assertIn('register int global_pin asm("r8")', out)


class LayoutTests(unittest.TestCase):
    def test_barrier_sharing_a_line(self):
        text = "void f(int *p)\n{\n    p = g(); __asm__(\"\" : \"+r\"(p)); h(p);\n    asm(\"\" : : \"r\"(p)); // keep p\n}\n"
        sites = minimize_pins.find_sites(text)
        out = minimize_pins.apply(text, sites, {s["id"] for s in sites})
        self.assertEqual(out, "void f(int *p)\n{\n    p = g(); h(p);\n}\n")


    def test_barrier_line_inside_a_macro(self):
        text = "#define M(x) do { \\\n    int y = (x); \\\n    asm(\"\" : \"+r\"(y)); \\\n    g(y); \\\n} while (0)\n"
        sites = minimize_pins.find_sites(text)
        out = minimize_pins.apply(text, sites, {s["id"] for s in sites})
        self.assertEqual(out, "#define M(x) do { \\\n    int y = (x); \\\n    g(y); \\\n} while (0)\n")

    def test_stale_register_comments_go_with_their_site(self):
        text = ("int f(int a)\n{\n    /* Retail keeps a in r4\n     * across the call. */\n"
                "    asm(\"\" : \"+r\"(a));\n    /* plain note */\n    asm(\"\" : : \"r\"(a));\n    return a;\n}\n")
        sites = minimize_pins.find_sites(text)
        out = minimize_pins.apply_clean(text, sites, {s["id"] for s in sites})
        self.assertEqual(out, "int f(int a)\n{\n    /* plain note */\n    return a;\n}\n")


class MinimizeTests(unittest.TestCase):
    def test_keeps_only_needed_sites(self):
        # Fake scorer: exact while the r4 pin and the "a,b" barrier remain;
        # each missing one adds 10 differences.
        def score(text):
            score.calls += 1
            missing = ('asm("r4")' not in text) + ('"r"(a), "r"(b)' not in text)
            return (0, 0, 0) if not missing else (1, 10 * missing, 0)
        score.calls = 0
        text, start, best, sites, removed = minimize_pins.minimize(SOURCE, score, log=lambda *_: None)
        self.assertEqual(best, (0, 0, 0))
        kept = sorted(s["var"] for s in sites if s["id"] not in removed)
        self.assertEqual(kept, ["a,b", "x"])
        self.assertIn('register int x asm("r4")', text)
        self.assertNotIn('register int y asm("r5")', text)

    def test_unbuildable_start_removes_nothing(self):
        text, start, best, sites, removed = minimize_pins.minimize(
            SOURCE, lambda t: (2, 10 ** 6, 0), log=lambda *_: None)
        self.assertEqual(removed, set())
        self.assertEqual(text, SOURCE)


if __name__ == "__main__":
    unittest.main()
