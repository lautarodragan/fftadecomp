import json
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_rom  # noqa: E402


class LinkAddressTests(unittest.TestCase):
    def test_default_is_rom_address(self):
        module = {"name": "M", "kind": "c", "offset": 0x1234}
        self.assertEqual(build_rom.module_link_base(module, 0x08000000), 0x08001234)

    def test_explicit_link_address(self):
        module = {"name": "M", "kind": "c", "offset": 0xFE1810, "link_address": 0x09FE3810}
        self.assertEqual(build_rom.module_link_base(module, 0x08000000), 0x09FE3810)

    def test_rejects_unaligned_or_non_integer(self):
        for value in (0x09FE3812, "0x09FE3810", True, -4):
            with self.subTest(value=value), self.assertRaises(SystemExit):
                build_rom.module_link_base(
                    {"name": "M", "kind": "c", "offset": 0, "link_address": value}, 0x08000000)

    def test_rejects_non_code_modules(self):
        with self.assertRaises(SystemExit):
            build_rom.module_link_base(
                {"name": "M", "kind": "asset", "offset": 0, "link_address": 0x09000000}, 0x08000000)

    def test_selected_link_addresses_are_monitor_run_addresses(self):
        config = json.loads((ROOT / "config/completed-build.json").read_text())
        for module in config["modules"]:
            if "link_address" in module:
                self.assertEqual(module["link_address"],
                                 config["rom_base"] + module["offset"] + 0x01002000,
                                 module["name"])


if __name__ == "__main__":
    unittest.main()
