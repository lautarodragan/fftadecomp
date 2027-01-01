"""tools/mod.py without a ROM: patches, copies and the published mods."""
import json
from pathlib import Path
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import mod


class ModTool(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.root = Path(self.directory.name) / "repo"
        for top in mod.TREE:
            (self.root / top).mkdir(parents=True)
        (self.root / "src/a.c").write_text("int a(void)\n{\n    return 1;\n}\n")
        (self.root / "mods/demo").mkdir(parents=True)

    def tearDown(self):
        self.directory.cleanup()

    def copy(self, name):
        path = Path(self.directory.name) / name
        path.mkdir()
        mod.prepare("demo", path, self.root)
        return path

    def test_edit_save_build_round_trip(self):
        edited = self.copy("edited")
        (edited / "src/a.c").write_text("int a(void)\n{\n    return b();\n}\n")
        (edited / "src/mods/demo/b.c").write_text("int b(void) { return 2; }\n")
        patch = mod.make_patch(self.root, edited)
        self.assertEqual(mod.patched_files(patch), ["src/a.c"])
        self.assertNotIn("b.c", patch)
        (self.root / "mods/demo/mod.patch").write_text(patch)
        (self.root / "mods/demo/b.c").write_text("int b(void) { return 2; }\n")
        built = self.copy("built")
        self.assertEqual((built / "src/a.c").read_text(), (edited / "src/a.c").read_text())
        self.assertIn("return 1", (self.root / "src/a.c").read_text())
        self.assertEqual(mod.added_modules("demo", built),
                         [{"name": "mod_demo_b", "source": "src/mods/demo/b.c"}])

    def test_changed_original_is_refused(self):
        edited = self.copy("edited")
        (edited / "src/a.c").write_text("int a(void)\n{\n    return 5;\n}\n")
        (self.root / "mods/demo/mod.patch").write_text(mod.make_patch(self.root, edited))
        (self.root / "src/a.c").write_text("int a(void)\n{\n    return 9;\n}\n")
        with self.assertRaises(mod.ModError):
            self.copy("built")

    def test_patch_scope_and_names(self):
        for path in ("tools/x.py", "src/../tools/x.py"):
            with self.assertRaises(mod.ModError):
                mod.patched_files(f"--- a/{path}\n+++ b/{path}\n")
        for name in ("../x", "A", "", "a/b"):
            with self.assertRaises(mod.ModError):
                mod.check_name(name)

    def test_removed_original_is_refused(self):
        edited = self.copy("edited")
        (edited / "src/a.c").unlink()
        with self.assertRaises(mod.ModError):
            mod.make_patch(self.root, edited)


class PublishedMods(unittest.TestCase):
    def test_every_mod_applies_to_the_current_source(self):
        config = json.loads((ROOT / "config/completed-build.json").read_text())
        selected = {m["source"] for m in config["modules"]}
        mods = sorted(p for p in (ROOT / "mods").iterdir() if p.is_dir())
        self.assertTrue(mods)
        for path in mods:
            with self.subTest(path.name), tempfile.TemporaryDirectory() as tmp:
                tree = Path(tmp) / "tree"
                tree.mkdir()
                self.assertTrue((path / "README.md").is_file())
                changed = mod.prepare(path.name, tree)
                self.assertTrue(changed or mod.added_modules(path.name, tree))
                for name in changed:
                    if name.endswith(".c"):
                        self.assertIn(name, selected)


if __name__ == "__main__":
    unittest.main()
