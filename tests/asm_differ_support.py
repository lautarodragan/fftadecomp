"""Skip helpers for tests that need the pinned asm-differ and its Python modules."""
import sys
from pathlib import Path
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import asmdiff  # noqa: E402

MISSING = asmdiff.missing_prerequisites()
REASON = ('asm-differ prerequisites not installed (' + ', '.join(MISSING) + '); run '
          '`python3 -m pip install -r tools/asmdiff-requirements.txt` (see docs/asm-diff.md)')

requires_asm_differ = unittest.skipIf(bool(MISSING) or not asmdiff.VENDOR.is_file(),
                                      REASON if MISSING else 'vendor/asm-differ not initialized')
