"""Original library assembly modules: evidence and raw-data rules."""
import json
import tempfile
import unittest
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import build_rom  # noqa: E402


class OriginalAssemblyTests(unittest.TestCase):
    def setUp(self):
        config = json.loads((ROOT / 'config/completed-build.json').read_text())
        self.modules = [m for m in config['modules'] if m['kind'] == 'assembly']

    def test_selected_assembly_modules_carry_evidence(self):
        self.assertTrue(self.modules)
        for module in self.modules:
            build_rom.validate_original_assembly(module, ROOT / module['source'])
            self.assertTrue(module['source'].endswith('.s'))

    def check_rejected(self, text, evidence=True):
        module = dict(self.modules[0])
        if not evidence:
            module['original_assembly'] = {'library': 'x'}
        with tempfile.NamedTemporaryFile('w', suffix='.s', dir=ROOT / 'src', delete=False) as handle:
            handle.write(text)
            path = Path(handle.name)
        try:
            module['source'] = str(path.relative_to(ROOT))
            with self.assertRaises(SystemExit):
                build_rom.validate_original_assembly(module, path)
        finally:
            path.unlink()

    def test_raw_data_and_missing_evidence_are_rejected(self):
        self.check_rejected('\t.incbin "baserom.gba"\n')
        self.check_rejected('label:\n\t.byte 0x12, 0x34\n')
        self.check_rejected('\t.include "../config/symbols.ld"\n')
        self.check_rejected('\tbx lr\n', evidence=False)


if __name__ == '__main__':
    unittest.main()
