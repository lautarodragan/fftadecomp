"""Guard against retail machine code pasted as text.

Binary files are covered by test_no_binary_artifacts.py. This test finds the same
bytes written as text: hex dumps, 0x/.word/.byte lists, whole-function disassembly
listings and base64 blobs, in source comments and in every other tracked text file.

It works on the shape of the text only, so it needs no ROM. Allowed: hashes and
commit ids (one 32-, 40- or 64-digit token that is not labelled as target bytes; in
a source comment a 64-digit one must be named, e.g. "SHA-256"), addresses, short
literals and instruction snippets that explain a decision. Describe a target by its
range, size and hash instead of by its bytes.
"""
import re
import subprocess
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
C_SUFFIXES = {'.c', '.h', '.s', '.inc'}
HASH_DIGITS = {32, 40, 64}
COMMENT_DIGITS = 20   # 10 bytes of hex in a source comment
LABELLED_DIGITS = 12  # 6 bytes when introduced by "target", "bytes", ...
TEXT_DIGITS = 32      # 16 bytes in docs, tools, tests and data
LIST_BYTES = 32       # 0x12345678, 0x... lists in a comment
LISTING_LINES = 6     # consecutive instruction lines in a comment

COMMENT = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*.*?\*/|//[^\n]*', re.S)
ADDRESS = re.compile(r'0[2-9][0-9A-Fa-f]{6}')
LABEL = re.compile(r'(?:\btarget|\bbytes|\bdump|\bhex|\bdisassembly)\b[^\n]{0,60}[:=]?\s*$', re.I)
HASH_NAME = re.compile(r'(?:\bsha-?\d+|\bcommit|\bblob|\bhash|\bdigest|\brevision)\b[^.;]{0,80}$', re.I)
MNEMONIC = (r'(?:push|pop|ldr(?:s?[bh])?|str[bh]?|movs?|adds?|subs?|cmp|cmn|tst|lsls?|lsrs?|asrs?|ands?|orrs?|eors?'
            r'|bics?|negs?|muls?|mvns?|adcs?|sbcs?|rors?|ldmia|stmia|swi|svc|nop|bx|bl|b(?:eq|ne|cs|cc|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)?)')
LISTING = re.compile(r'(?:(?:0x)?[0-9a-fA-F]{6,8}:?\s+)?(?:(?:[0-9a-fA-F]{2,4}\s+){1,4})?' + MNEMONIC +
                     r'(?:\.n|\.w)?\s+(?:\{|r\d+\b|sp\b|lr\b|#|0x|[.\w]*[0-9_]\w*\b(?:\s|$))', re.I)
BASE64 = re.compile(r'(?<![A-Za-z0-9+/_.-])[A-Za-z0-9+/]{64,}={0,2}(?![A-Za-z0-9+/_-])')


def comment_blocks(text):
    """Yield (offset, text) of comments; consecutive // lines form one block."""
    start = end = None
    for match in COMMENT.finditer(text):
        token = match[0]
        if token[0] != '/':
            continue
        if start is not None and token.startswith('//') and text.startswith('//', start) \
                and not text[end:match.start()].strip() and text.count('\n', end, match.start()) <= 1:
            end = match.end()
            continue
        if start is not None:
            yield start, text[start:end]
        start, end = match.start(), match.end()
    if start is not None:
        yield start, text[start:end]


def words(text):
    """Yield (offset, word); comment leaders and list punctuation are not words."""
    for match in re.finditer(r'[^\s,;]+', text):
        word, offset = match[0], match.start()
        leader = re.match(r'(?:/\*+|//+|\*+(?!/)|")', word)
        if leader:
            word, offset = word[leader.end():], offset + leader.end()
        word = re.sub(r'(?:["\'.]|\*/)+$', '', word)
        if word:
            yield offset, word


def hex_runs(text):
    """Yield (offset, [words]) for maximal runs of words made only of hex digits."""
    run, start = [], 0
    for offset, word in words(text):
        # Short words of odd length ("def", "add") are prose or code, not bytes.
        if re.fullmatch(r'(?:[0-9a-fA-F]{2}){1,4}|[0-9a-fA-F]{9,}', word):
            if not run:
                start = offset
            run.append(word)
        elif not re.fullmatch(r'\.\.\.|[0-9a-fA-F]{6,8}:|(?:0x)[0-9a-fA-F]{6,8}:', word):
            if run:
                yield start, run
            run = []
    if run:
        yield start, run


def is_dump(text, offset, run, limit, labelled_limit, source=False):
    digits = ''.join(run)
    if not re.search(r'[a-fA-F]', digits) or not re.search(r'\d', digits):
        return False
    if all(ADDRESS.fullmatch(word) for word in run):
        return False
    before = text[max(0, offset - 90):offset]
    named = HASH_NAME.search(before)
    labelled = bool(LABEL.search(before)) and not named
    if source and len(run) == 1 and len(digits) == 64 and not named:
        return True  # 32 bytes of code look like a SHA-256; a comment has to say which hash it is
    if len(run) == 1 and len(digits) in HASH_DIGITS and not labelled:
        return False
    return len(digits) >= (labelled_limit if labelled else limit)


def hex_list_bytes(text):
    """Yield (offset, bytes) for runs of 0x literals / .word and .byte operands."""
    total = count = start = 0
    for offset, word in list(words(text)) + [(len(text), '<end>')]:
        if re.fullmatch(r'0[xX][0-9a-fA-F]{1,8}[uUlL]*', word):
            start = start if count else offset
            count += 1
            total += (len(re.sub(r'[uUlL]+$', '', word)) - 1) // 2
        elif not re.fullmatch(r'\.(?:word|long|[24]?byte|h?word|short|inst)', word):
            if count >= 8:
                yield start, total
            total = count = 0


def find_hex_dumps(name, text):
    """Return ['name:line: reason'] for machine code written out as text."""
    found = []
    source = Path(name).suffix.lower() in C_SUFFIXES

    def report(offset, reason):
        found.append(f'{name}:{text.count(chr(10), 0, offset) + 1}: {reason}')

    for base, block in comment_blocks(text) if source else [(0, text)]:
        if source or not name.endswith(('.json', '.csv')):
            for offset, run in hex_runs(block):
                limits = (COMMENT_DIGITS, LABELLED_DIGITS) if source else (TEXT_DIGITS, TEXT_DIGITS)
                if is_dump(block, offset, run, *limits, source):
                    report(base + offset, f'hex dump of {len("".join(run)) // 2} bytes')
        else:
            # Data files: any single value, except hashes.
            for match in re.finditer(r'(?<![0-9A-Za-z])(?:[0-9a-fA-F]{2,}[ \t]*){1,}(?![0-9A-Za-z])', block):
                run = match[0].split()
                if is_dump('', 0, run, TEXT_DIGITS, TEXT_DIGITS):
                    report(match.start(), f'hex dump of {len("".join(run)) // 2} bytes')
        for match in BASE64.finditer(block):
            value = match[0]
            if all(re.search(kind, value) for kind in ('[A-Z]', '[a-z]', r'\d')) and not \
                    re.fullmatch(r'[0-9a-fA-F]+', value):
                report(base + match.start(), f'base64 blob of {len(value)} characters')
        if not source:
            continue
        for offset, size in hex_list_bytes(block):
            if size >= LIST_BYTES:
                report(base + offset, f'list of hex literals, {size} bytes')
        streak, position = 0, 0
        for line in block.split('\n') + ['']:
            streak = streak + 1 if LISTING.match(line.strip().lstrip('/* \t')) else 0
            if streak == LISTING_LINES:
                report(base + position, 'disassembly listing')
            position += len(line) + 1
    return found


def tracked_text(root=ROOT):
    listing = subprocess.run(['git', '-C', str(root), 'ls-files', '-s', '-z'], capture_output=True, check=True).stdout
    for entry in listing.split(b'\0'):
        if not entry or entry.startswith(b'160000'):
            continue
        name = entry.split(b'\t', 1)[1].decode()
        try:
            yield name, (root / name).read_text(encoding='utf-8')
        except (UnicodeDecodeError, OSError):
            continue


class NoHexDumpsTest(unittest.TestCase):
    def test_repository_has_no_hex_dumps(self):
        found = [item for name, text in tracked_text() for item in find_hex_dumps(name, text)]
        self.assertFalse(found, 'machine code is written out as text; keep the range, size and hash instead:\n  ' +
                         '\n  '.join(found[:40]))

    # The samples below are synthetic digits, not code from any ROM.
    SAMPLE = ''.join(f'{(i * 37 + 11) % 256:02x}' for i in range(64))

    def assert_dump(self, name, text):
        self.assertTrue(find_hex_dumps(name, text), text)

    def assert_clean(self, name, text):
        self.assertEqual(find_hex_dumps(name, text), [])

    def test_dumps_are_reported(self):
        s = self.SAMPLE
        pairs = ' '.join(re.findall('..', s[:32]))
        quads = ' '.join(re.findall('....', s[:32]))
        rows = '\n * '.join(re.findall('.{64}', s))
        self.assert_dump('a.c', f'/* Complete target, 64 bytes.\n * {rows}\n */\nint x;\n')
        self.assert_dump('a.c', f'// Target: {s}\n')
        self.assert_dump('a.c', f'// Target bytes: {s[:64]}\n')       # as long as a SHA-256, but labelled
        self.assert_dump('a.c', f'/* 0x08012344:\n * {s[:64]}\n */\n')  # as long, and nothing says it is a hash
        self.assert_dump('a.c', f'/* Target bytes:\n *   {s[:33]}\n */\n')  # odd length
        self.assert_dump('a.c', f'/* {pairs} */\n')
        self.assert_dump('a.c', f'// part one\n// {quads[:19]}\n// {quads[20:]}\n')
        self.assert_dump('a.h', f'/* Target: {s[:16]} */\n')
        self.assert_dump('a.c', '/* pool: ' + ', '.join(f'0x{s[i:i + 8]}' for i in range(0, 64, 8)) + ' */\n')
        self.assert_dump('a.c', '/* ' + ' '.join(f'.word 0x{s[i:i + 8]}' for i in range(0, 64, 8)) + ' */\n')
        self.assert_dump('docs/a.md', f'The body is\n\n    {pairs}\n')
        self.assert_dump('tools/a.py', f'CODE = "{s}"\n')
        self.assert_dump('data/a.json', f'{{"bytes": "{s}"}}\n')
        self.assert_dump('data/a.csv', f'1,{pairs},x\n')
        self.assert_dump('a.c', '/* ' + 'QmFzZTY0IHNhbXBsZSwgbm90IGEgUk9N' * 3 + ' */\n')
        self.assert_dump('a.c', '/*\n' + ' *   ldr r0, [r1, #4]\n *   movs r2, #0\n' * 3 + ' */\n')

    def test_hashes_addresses_and_short_notes_are_allowed(self):
        s = self.SAMPLE
        self.assert_clean('a.c', f'/* Upstream commit: {s[:40]}\n * Original SHA-256: {s[:64]}\n */\n')
        self.assert_clean('a.c', f'/* Git blob {s[:40]}, commit {s[40:80]}. */\n')
        self.assert_clean('a.c', f'/* sha1 of the ROM bytes {s[:40]}. */\n')
        self.assert_clean('tools/a.py', f'PIN = "{s[:40]}"\n\n\ndef main():\n    pass\n')
        self.assert_clean('a.c', '/* Complete target [0x08012344, 0x08012388), 68 bytes, 30 instructions. */\n')
        self.assert_clean('a.c', '/* callers: 08012344 08012388 080123CC 08012400 */\n')
        self.assert_clean('a.c', '/* literals 0x08012344, 0x0000F7FF and 0x1F6 */\n')
        self.assert_clean('a.c', '/* keeps `movs r0, #1` before\n * ldr r1, [r2] */\n')
        self.assert_clean('a.c', 'const unsigned char text[] = { 0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0 };\n')
        self.assert_clean('data/a.json', f'{{"sha256": "{s[:64]}"}}\n')
        self.assert_clean('data/a.csv', f'0x08012344,60,{s[:64]},c\n')


if __name__ == '__main__':
    unittest.main()
