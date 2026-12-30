"""Guard against committing ROM bytes or other binary artifacts.

The repository must never contain retail ROM bytes, extracted assets or build
products. This test fails if a tracked file has a binary-artifact extension or
binary content (a NUL byte or bytes that are not valid UTF-8), unless the path
is on the explicit allowlist below. Submodule gitlinks are skipped.
"""
import subprocess
import sys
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


def tracked_files():
    out = subprocess.run(['git', '-C', str(ROOT), 'ls-files', '-s', '-z'],
                         capture_output=True, check=True).stdout
    for entry in out.split(b'\0'):
        if not entry:
            continue
        meta, path = entry.split(b'\t', 1)
        if meta.startswith(b'160000'):  # submodule gitlink
            continue
        yield path.decode()


def is_binary(path):
    data = (ROOT / path).read_bytes()
    if b'\0' in data:
        return True
    try:
        data.decode('utf-8')
    except UnicodeDecodeError:
        return True
    return False


def test_no_unexpected_binary_files():
    offenders = []
    for path in tracked_files():
        if path in ALLOWED_BINARY or not (ROOT / path).is_file():
            continue
        if Path(path).suffix.lower() in BINARY_EXTENSIONS:
            offenders.append(f'{path} (binary extension)')
        elif is_binary(path):
            offenders.append(f'{path} (binary content)')
    assert not offenders, ('binary artifacts are tracked; ROM bytes, assets and build products must '
                           'never be committed:\n  ' + '\n  '.join(offenders))


def test_allowlist_entries_still_exist():
    tracked = set(tracked_files())
    stale = sorted(ALLOWED_BINARY - tracked)
    assert not stale, f'remove stale allowlist entries: {stale}'


def test_quick_match_refuses_tracked_work_dir(tmp_path):
    import quick_match
    import pytest
    with pytest.raises(SystemExit) as raised:
        quick_match.check_work_dir(ROOT / 'e8' / 'wr1')
    assert 'refusing' in str(raised.value)
    quick_match.check_work_dir(tmp_path / 'w')          # outside the checkout
    quick_match.check_work_dir(ROOT / 'build' / 'quick-match')  # git-ignored
