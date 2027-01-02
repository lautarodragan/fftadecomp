"""tools/names.py and tools/rename_plan.py: the lists, and renaming in a small tree."""
import json
from pathlib import Path
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import names
import rename_plan
from rename_plan import Plan, RenameError, Source, Tree


def module(name, offset, source, **more):
    return {"name": name, "kind": "c", "offset": offset, "size": 16, "source": source,
            "functions": [{"name": name, "offset": offset, "size": 16}], **more}


class Parsing(unittest.TestCase):
    def labels(self, text):
        s = Source(text)
        return {label.ident: s.tokens[label.string] for label in s.labels}

    def test_labels_belong_to_their_declaration(self):
        self.assertEqual(self.labels(
            'extern u8 a[3][20] __asm__("x");\n'
            'void f(u8 b) __asm__("y"); /* g() __asm__("no") */\n'
            'extern void (*const cell[])(void *, u32) asm("z");\n'
            'void g(void) { asm("bl x"); { register int r __asm__("r4"); } }\n'),
            {"a": '"x"', "f": '"y"', "cell": '"z"', "r": '"r4"'})

    def test_declaration(self):
        tokens = rename_plan.TOKEN.findall("struct S { u8 a; };\nextern struct S a;\nint f(void) { return a.a; }")
        at = rename_plan.declaration(tokens, "a")
        self.assertEqual("".join(tokens[:at]).splitlines()[-1], "extern struct S a")
        self.assertIsNone(rename_plan.declaration(tokens, "f"))


class SmallTree(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.addCleanup(self.directory.cleanup)
        self.root = Path(self.directory.name)
        self.write("include/u.h", "extern int Shared(int x);\n")
        self.write("src/a.c", '#include "u.h"\nint Real(int x) __asm__("func_08001000");\n'
                              'int Real(int x) { return Shared(x); } /* func_08001000 and Apple */\n')
        self.write("src/b.c", '#include "u.h"\nextern int Apple(int x);\nextern u8 state[];\n'
                              'int B(void) { asm("bl Apple"); return Apple(state[0]) + Shared(1); }\n')
        self.write("asm/b.s", ".global Apple\n.thumb_set Apple, 0x08001001\n.global state\n.set state, 0x02000000\n")
        self.write("asm/external_thumb_symbols.s",
                   ".ifndef OMIT_func_08001000\n.global func_08001000\n.thumb_set func_08001000, 0x08001001\n.endif\n"
                   ".ifndef OMIT_Shared\n.global Shared\n.thumb_set Shared, 0x08002001\n.endif\n")
        self.write("config/symbols.ld", "gOther = 0x03000000;\n")
        config = {"modules": [
            module("func_08001000", 0x1000, "src/a.c", external_exclude_symbols=["func_08001000"]),
            module("B", 0x1010, "src/b.c", external_symbol_supplement="asm/b.s")]}
        self.write("config/completed-build.json", json.dumps(config))

    def write(self, path, text):
        (self.root / path).parent.mkdir(parents=True, exist_ok=True)
        (self.root / path).write_text(text)

    def test_every_name_of_an_address(self):
        tree = Tree(self.root)
        wanted = {0x08001000: "GiveCard", 0x02000000: "gGame"}
        plan = Plan(tree, wanted)
        self.assertEqual(plan.files["src/a.c"], '#include "u.h"\nint GiveCard(int x);\n'
                         'int GiveCard(int x) { return Shared(x); } /* GiveCard and Apple */\n')
        self.assertIn('asm("bl GiveCard"); return GiveCard(gGame[0]) + Shared(1)', plan.files["src/b.c"])
        self.assertIn(".ifndef OMIT_GiveCard\n.global GiveCard\n.thumb_set GiveCard, 0x08001001",
                      plan.files["asm/external_thumb_symbols.s"])
        self.assertEqual(plan.files["asm/b.s"], ".global gGame\n.set gGame, 0x02000000\n")
        self.assertNotIn("include/u.h", plan.files)
        row = names.with_functions(tree, plan, tree.modules[0], wanted, {})
        self.assertEqual((row["name"], row["functions"][0]["name"], row["external_exclude_symbols"]),
                         ("GiveCard", "GiveCard", ["GiveCard"]))

    def test_applying_again_changes_nothing(self):
        tree = Tree(self.root)
        plan = Plan(tree, {0x08001000: "GiveCard"})
        for path, text in plan.files.items():
            self.write(path, text)
        config = {"modules": [names.with_functions(tree, plan, m, {0x08001000: "GiveCard"}, {})
                              for m in tree.modules]}
        self.write("config/completed-build.json", json.dumps(config))
        self.assertEqual(Plan(Tree(self.root), {0x08001000: "GiveCard"}).files, {})

    def test_names_that_change_the_code_keep_the_old_symbol(self):
        plan = Plan(Tree(self.root), {0x08001000: "GiveCard"}, keep={("B", 0x08001000): "old"})
        self.assertIn("#define GiveCard Apple", plan.files["src/b.c"])
        self.assertIn("Apple(state[0])", plan.files["src/b.c"])
        self.assertIn("Apple, 0x08001001", plan.files.get("asm/b.s", plan.tree.read("asm/b.s")))

    def test_second_view_gets_a_label(self):
        self.write("src/b.c", "extern u8 state[];\nextern int words[];\nint B(void) { return state[0] + state[1] + words[0]; }\n")
        self.write("asm/b.s", ".global state\n.set state, 0x02000000\n.global words\n.set words, 0x02000000\n")
        text = Plan(Tree(self.root), {0x02000000: "gGame"}, views={("B", 0x02000000)}).files["src/b.c"]
        self.assertEqual(text, 'extern u8 gGame[];\nextern int words[] __asm__("gGame");\n'
                               "int B(void) { return gGame[0] + gGame[1] + words[0]; }\n")

    def test_collisions_are_refused(self):
        for wanted in ({0x08001000: "Shared"}, {0x08001000: "B"}, {0x08001000: "gOther"},
                       {0x08001000: "Same", 0x02000000: "Same"}):
            with self.subTest(wanted), self.assertRaises(RenameError):
                Plan(Tree(self.root), wanted)

    def test_local_names(self):
        plan = Plan(Tree(self.root), {}, [("src/a.c", "x", "card")])
        self.assertIn("int Real(int card) { return Shared(card); }", plan.files["src/a.c"])
        with self.assertRaises(RenameError):
            Plan(Tree(self.root), {}, [("src/a.c", "x", "Shared")])


class PublishedLists(unittest.TestCase):
    def test_lists_are_valid_and_applied(self):
        tree, rows = Tree(ROOT), names.read_lists()
        names.check_rows(rows, tree)
        self.assertTrue(rows)
        wanted, _, moves = names.requests(rows, tree)
        self.assertEqual(moves, {}, "run tools/names.py apply")
        for address, name in wanted.items():
            if address in tree.owner:
                self.assertEqual(tree.owner[address][1]["name"], name, "run tools/names.py apply")


if __name__ == "__main__":
    unittest.main()
