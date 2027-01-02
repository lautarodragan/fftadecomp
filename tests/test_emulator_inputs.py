"""tools/emulator: the published input scripts use known commands and names."""
from pathlib import Path
import re
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools/emulator"))
import compare


class Inputs(unittest.TestCase):
    def test_expansion(self):
        self.assertEqual(list(compare.expand(["press 2 A 9", "# note", "run 3 -"])),
                         ["run 6 A", "run 9 -"] * 2 + ["run 3 -"])
        first = list(compare.expand(["fuzz 5 20"]))
        self.assertEqual(first, list(compare.expand(["fuzz 5 20"])))
        self.assertEqual(len(first), 40)

    def test_published_scripts(self):
        known = set(re.findall(r'"([a-z-]+) ?[%"]', (ROOT / "tools/emulator/pair.c").read_text()))
        known |= {"reset", "different-games"}
        saved = set()
        for name in ("new-game", "first-battles", "ivalice", "save-and-load", "herb-picking",
                     "breaking-a-law", "red-card",
                     "law-cards"):
            for line in compare.expand((compare.INPUTS / (name + ".txt")).read_text().splitlines()):
                command, *values = line.split()
                self.assertIn(command, known, f"{name}: {line}")
                if command in ("save", "write-save"):
                    saved.add(values[0])
                if command in ("load", "read-save"):
                    self.assertIn(values[0], saved, f"{name}: {line}")


if __name__ == "__main__":
    unittest.main()
