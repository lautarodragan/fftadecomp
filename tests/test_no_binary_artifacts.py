"""Guard against committing ROM bytes or other binary artifacts.

The repository must never contain retail ROM bytes, extracted assets or build
products. This test fails if a tracked file has a binary-artifact extension or
binary content (a NUL byte or bytes that are not valid UTF-8), unless the path
is on the explicit allowlist below. Submodule gitlinks are skipped.

These are unittest cases so that `python3 -m unittest discover -s tests` runs
them (pytest collects them too); plain pytest-style functions would be skipped.
"""
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

# Each entry is a binary file that legitimately belongs in the repository.
ALLOWED_BINARY = {
    # Website background image; licensing recorded in assets/ATTRIBUTION.md.
    # It is a promotional wallpaper, not ROM data.
    'assets/vendor/ffta-official-wallpaper.jpg',
    # Pixelify Sans web font for the website, under the SIL OFL
    # (assets/vendor/Pixelify-OFL.txt).
    'assets/vendor/pixelify.ttf',
}

BINARY_EXTENSIONS = {
    '.bin', '.gba', '.agb', '.elf', '.o', '.obj', '.a', '.so', '.sav', '.srm', '.sa1',
    '.lz', '.lz77', '.rl', '.huff', '.4bpp', '.8bpp', '.1bpp', '.gbapal', '.pal', '.raw',
    '.dat', '.dump', '.zip', '.7z', '.gz', '.xz', '.bz2', '.tar', '.pyc', '.exe',
    '.png', '.bmp', '.gif', '.jpg', '.jpeg', '.ttf', '.otf', '.woff', '.woff2',
}


def tracked_files(root=ROOT):
    out = subprocess.run(['git', '-C', str(root), 'ls-files', '-s', '-z'],
                         capture_output=True, check=True).stdout
    for entry in out.split(b'\0'):
        if not entry:
            continue
        meta, path = entry.split(b'\t', 1)
        if meta.startswith(b'160000'):  # submodule gitlink
            continue
        yield path.decode()


def is_binary(path):
    data = path.read_bytes()
    if b'\0' in data:
        return True
    try:
        data.decode('utf-8')
    except UnicodeDecodeError:
        return True
    return False


def find_offenders(root=ROOT, allowed=frozenset(ALLOWED_BINARY)):
    offenders = []
    for path in tracked_files(root):
        if path in allowed or not (root / path).is_file():
            continue
        if Path(path).suffix.lower() in BINARY_EXTENSIONS:
            offenders.append(f'{path} (binary extension)')
        elif is_binary(root / path):
            offenders.append(f'{path} (binary content)')
    return offenders


class NoBinaryArtifactsTest(unittest.TestCase):
    def test_no_unexpected_binary_files(self):
        offenders = find_offenders()
        self.assertFalse(offenders, 'binary artifacts are tracked; ROM bytes, assets and build products '
                                    'must never be committed:\n  ' + '\n  '.join(offenders))

    def test_allowlist_entries_still_exist(self):
        stale = sorted(ALLOWED_BINARY - set(tracked_files()))
        self.assertFalse(stale, f'remove stale allowlist entries: {stale}')

    def test_planted_binaries_are_reported(self):
        # The guard itself must fire: plant synthetic binaries in a throwaway repository.
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            subprocess.run(['git', 'init', '-q', tmp], check=True)
            (root / 'ok.c').write_text('int x;\n')
            (root / 'o.bin').write_text('text with a forbidden extension\n')
            (root / 'nul.txt').write_bytes(b'a\0b')
            (root / 'latin.txt').write_bytes(b'\xb5')
            subprocess.run(['git', '-C', tmp, 'add', '-f', '.'], check=True)
            self.assertEqual(sorted(find_offenders(root)),
                             ['latin.txt (binary content)', 'nul.txt (binary content)',
                              'o.bin (binary extension)'])

    def test_quick_match_refuses_tracked_work_dir(self):
        import quick_match
        with self.assertRaises(SystemExit) as raised:
            quick_match.check_work_dir(ROOT / 'e8' / 'wr1')
        self.assertIn('refusing', str(raised.exception))
        with tempfile.TemporaryDirectory() as tmp:
            quick_match.check_work_dir(Path(tmp) / 'w')  # outside the checkout
        quick_match.check_work_dir(ROOT / 'build' / 'quick-match')  # git-ignored


if __name__ == '__main__':
    unittest.main()
