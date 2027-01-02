"""Work out a rename in the source tree, file by file. Used by tools/names.py.

One address has many names here: each module binds the names it uses to
addresses (asm/interfaces/*.s, asm/external_thumb_symbols.s, config/symbols.ld)
and C can add another with __asm__("name"). So a rename cannot be a search for
one word. This module finds what every identifier of every file stands for, and
gives all names of a listed address the new one.

Nothing here writes to the tree; Plan.files holds the new texts.
"""
from collections import Counter, defaultdict
import json
from pathlib import Path
import posixpath
import re

import shiftable_objects as objects

ROM = range(0x08000000, 0x0A000000)
SHARED = "asm/external_thumb_symbols.s"
SCRIPT = "config/symbols.ld"
WORD = re.compile(r"[A-Za-z_]\w*")
TOKEN = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])+\''
                   r'|[A-Za-z_]\w*|\d[\w.]*|\s+|.', re.S)
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*["<]([^">\n]+)[">]', re.M)
ASM_WORDS = ("__asm__", "asm", "__asm")
C_WORDS = set("""auto break case char const continue default do double else enum extern float for
    goto if int long register return short signed sizeof static struct switch typedef union unsigned
    void volatile while inline asm __asm__ __attribute__ u8 u16 u32 s8 s16 s32 bool8 NULL""".split())


# Names that the compiler writes into the code by itself (libgcc and friends).
COMPILER_NAMES = re.compile(r"__\w+|_call_via_r\d+|mem(cpy|set|cmp)")


class RenameError(Exception):
    pass


def entry_of(value, thumb, entries):
    """The address a name stands for. Code is meant only with the Thumb bit (or ARM)."""
    plain = value & ~1
    if plain in entries:
        mode = entries[plain]
        if mode == "arm":
            return value
        return plain if thumb or value & 1 else ("even", value)
    return value


class Label:
    """identifier ... __asm__("name"), by token positions."""
    __slots__ = ("ident", "at", "first", "last", "string")

    def __init__(self, ident, at, first, last, string):
        self.ident, self.at, self.first, self.last, self.string = ident, at, first, last, string


def find_labels(tokens):
    """Labels of declarations. Ordinary asm statements have no declarator before them."""
    solid = [i for i, t in enumerate(tokens) if not t.isspace() and not t.startswith(("/*", "//"))]
    rows = []
    for n, i in enumerate(solid):
        if tokens[i] not in ASM_WORDS or n + 3 >= len(solid) or n == 0:
            continue
        a, b, c = (solid[n + k] for k in (1, 2, 3))
        if tokens[a] != "(" or not tokens[b].startswith('"') or tokens[c] != ")":
            continue
        at = _declarator(tokens, solid, n - 1)
        if at is not None:
            rows.append(Label(tokens[at], at, i, c, b))
    return rows


def _declarator(tokens, solid, n):
    """The name declared by the tokens that end at solid[n]: x, x[3], f(int), (*f)(int)."""
    while n >= 0:
        t = tokens[solid[n]]
        if t in ")]":
            opening, depth, end = {")": "(", "]": "["}[t], 0, n
            while n >= 0:
                u = tokens[solid[n]]
                depth += (u == t) - (u == opening)
                if depth == 0:
                    break
                n -= 1
            if n <= 0:
                return None
            before = tokens[solid[n - 1]]
            if t == ")" and not (WORD.fullmatch(before) and before not in C_WORDS) and before not in ")]":
                inside = solid[n + 1:end]                 # (*name) or (*const name[3])
                if inside and tokens[inside[0]] == "*":
                    return _declarator(tokens, solid, end - 1)
                return None
            n -= 1
            continue
        return solid[n] if WORD.fullmatch(t) and t not in C_WORDS else None
    return None


def declaration(tokens, ident):
    """Token position of the ';' that ends the only-declaring statement of ident, or None."""
    solid = [i for i, t in enumerate(tokens) if not t.isspace() and not t.startswith(("/*", "//"))]
    depth, start = 0, 0
    for n, i in enumerate(solid):
        t = tokens[i]
        if len(t) == 1:
            depth += (t in "{(") - (t in "})")
        if t in (";", "}") and depth == 0:
            if t == ";" and n > start and tokens[solid[start]] != "typedef":
                at = _declarator(tokens, solid, n - 1)
                if at is not None and tokens[at] == ident:
                    return i
            start = n + 1
    return None


class Source:
    def __init__(self, text):
        self.text = text
        self.c = None

    @property
    def tokens(self):
        if self.c is None:
            self.c = TOKEN.findall(self.text)
        return self.c

    @property
    def labels(self):
        if not hasattr(self, "_labels"):
            self._labels = find_labels(self.tokens) if "asm" in self.text else []
        return self._labels

    @property
    def asm_words(self):
        """Names inside the strings of asm statements, such as "bl name"."""
        if not hasattr(self, "_asm_words"):
            labels = {label.string for label in self.labels}
            self._asm_words = set() if "asm" not in self.text else {
                w for i, t in enumerate(self.tokens) if t[0] == '"' and i not in labels
                for w in WORD.findall(t.replace("\\n", " ").replace("\\t", " "))}
        return self._asm_words

    @property
    def words(self):
        """Identifiers outside comments and strings."""
        if not hasattr(self, "_words"):
            self._words = Counter(t for t in self.tokens if t[0].isalpha() or t[0] == "_")
        return self._words


class Tree:
    """The files of a checkout that carry names, and what each name means in them."""

    def __init__(self, root):
        self.root = Path(root)
        self.cache = {}
        self.config = json.loads((self.root / "config/completed-build.json").read_text())
        self.modules = self.config["modules"]
        self.by_source = defaultdict(list)
        self.entries, self.owner = {}, {}
        for m in self.modules:
            self.by_source[m["source"]].append(m)
            for f in m["functions"]:
                address = 0x08000000 + f["offset"]
                self.owner[address] = (m, f)
                self.entries[address] = "thumb"
        self.shared = objects.parse_bindings(self.read(SHARED))
        self.script = {n: (int(v, 0), False)
                       for n, v in objects.SCRIPT_BINDING.findall(self.read(SCRIPT))}
        # Two functions are bound here too, without the Thumb bit. They are only called.
        self.script = {n: (v | 1, True) if v in self.entries else (v, t)
                       for n, (v, t) in self.script.items()}
        self.supplements = {}
        self.users = defaultdict(list)               # file -> modules that read it
        self.closure = {}
        for m in self.modules:
            path = m.get("external_symbol_supplement")
            if path and path not in self.supplements:
                self.supplements[path] = objects.parse_bindings(self.read(path))
            self.closure[m["name"]] = files = self._closure(m["source"])
            for f in files:
                self.users[f].append(m)
        self._arm_entries()

    def _arm_entries(self):
        """A binding with an even value and no Thumb attribute is how ARM entries look,
        but only assembly sources may define ARM code here."""
        for m in self.modules:
            if m["kind"] == "assembly":
                text = self.read(m["source"])
                if re.search(r"^\s*\.(arm|code\s+32)\b", text, re.M):
                    for f in m["functions"]:
                        self.entries[0x08000000 + f["offset"]] = "arm"

    def read(self, path):
        return self.source(path).text

    def source(self, path):
        if path not in self.cache:
            self.cache[path] = Source((self.root / path).read_text())
        return self.cache[path]

    def exists(self, path):
        return path in self.cache or (self.root / path).is_file()

    def _includes(self, path):
        if not hasattr(self, "_inc"):
            self._inc = {}
        if path not in self._inc:
            rows = []
            for name in INCLUDE.findall(self.read(path)):
                for base in (posixpath.dirname(path), "include"):
                    target = posixpath.normpath(posixpath.join(base, name))
                    if self.exists(target):
                        rows.append(target)
                        break
            self._inc[path] = rows
        return self._inc[path]

    def _closure(self, path):
        found, todo = [], [path]
        while todo:
            p = todo.pop()
            if p not in found:
                found.append(p)
                todo += self._includes(p)
        return found

    def own(self, module):
        """{link name: address} of the functions a module defines."""
        return {f.get("link_symbol", module.get("link_symbol", f["name"])): 0x08000000 + f["offset"]
                for f in module["functions"] if not f["name"].startswith("Compiler")}

    def lookup(self, module, name):
        """Address bound to a link name in one module, or None."""
        own = self.own(module)
        if name in own:
            return own[name]
        row = self.script.get(name) or self.supplements.get(
            module.get("external_symbol_supplement"), {}).get(name)
        if row is None and module.get("external_symbols", True) \
                and name not in module.get("external_exclude_symbols", []):
            row = self.shared.get(name)
        return entry_of(*row, self.entries) if row else None

    def labels(self, module):
        """{identifier: {link name}} from the asm labels a module's files declare."""
        rows = defaultdict(set)
        for path in self.closure[module["name"]]:
            if path.endswith((".c", ".h")):
                s = self.source(path)
                for label in s.labels:
                    rows[label.ident].add(s.tokens[label.string][1:-1])
        return rows


class Plan:
    """New texts for a list of {address: name} and {(file, old): new} changes.

    ``keep`` holds the modules whose generated code depends on a name:
    {(module, address): "label" | "old"}; see names.py for when that happens.
    ``views`` are (module, address) pairs in which two declarations of one
    address cannot share a name because their types differ.
    """

    def __init__(self, tree, names, local=(), keep=None, views=()):
        self.tree, self.names, self.keep, self.views = tree, names, keep or {}, set(views)
        self.local = defaultdict(dict)
        for path, old, new in local:
            self.local[path][old] = new
        self.files, self.touched, self.notes, self.clashes = {}, set(), [], []
        self.idents = defaultdict(dict)       # file -> {identifier: new identifier}
        self.links = defaultdict(dict)        # file -> {label string: new label string}
        self.strings = defaultdict(dict)      # file -> {name in asm text: new name}
        self.add_label = defaultdict(dict)    # file -> {identifier: label to add}
        self.defines = defaultdict(dict)      # file -> {new name: old identifier}
        self._collisions()
        self._modules()
        self._local_collisions()
        self._write_sources()
        self._write_bindings()
        self._refuse_clashes()

    def _refuse_clashes(self):
        if self.clashes:
            raise RenameError("\n  ".join(sorted(set(self.clashes))))

    def _collisions(self):
        taken = defaultdict(list)
        for address, name in self.names.items():
            taken[name].append(address)
        twice = {n: a for n, a in taken.items() if len(a) > 1}
        if twice:
            raise RenameError("one name for two addresses: " + ", ".join(
                f"{n} ({', '.join(f'{x:#010x}' for x in a)})" for n, a in twice.items()))
        wanted = {n: a[0] for n, a in taken.items()}
        t = self.tree
        bad = []
        for table in (t.shared, t.script, *t.supplements.values()):
            for name, row in table.items():
                address = entry_of(*row, t.entries)
                if address in self.names and COMPILER_NAMES.fullmatch(name) \
                        and self.names[address] != name:
                    bad.append(f"{address:#010x} is {name}: the compiler itself uses that name")
        bad = sorted(set(bad))
        for where, table in ((SHARED, t.shared), (SCRIPT, t.script), *t.supplements.items()):
            for name in wanted.keys() & table.keys():
                address = entry_of(*table[name], t.entries)
                if address != wanted[name] and address not in self.names:
                    bad.append(f"{name} is already {table[name][0]:#010x} in {where}; "
                               "list that address with a name of its own")
        for m in t.modules:
            for f in m["functions"]:
                at = 0x08000000 + f["offset"]
                if f["name"] in wanted and wanted[f["name"]] != at and at not in self.names:
                    bad.append(f"{f['name']} is already the function at {at:#010x}")
        if bad:
            raise RenameError("name already in use:\n  " + "\n  ".join(bad))
        self.wanted = wanted

    def _put(self, table, path, key, value):
        old = table[path].setdefault(key, value)
        if old != value:
            self.clashes.append(f"{path}: {key} would need two new names, {old} and {value} "
                                "(the file is shared by modules that bind it differently)")

    def _modules(self):
        """Decide the identifiers of every module that mentions a listed address."""
        t = self.tree
        by_value = defaultdict(set)           # address -> link names anywhere (quick filter)
        for table in (t.shared, t.script, *t.supplements.values()):
            for name, row in table.items():
                by_value[entry_of(*row, t.entries)].add(name)
        interesting = set()
        for address in self.names:
            interesting |= by_value.get(address, set())
            if address in t.owner:
                m, f = t.owner[address]
                interesting.add(f.get("link_symbol", m.get("link_symbol", f["name"])))
        self.affected, self.settled = set(), set()
        if not interesting:
            return
        pattern = {path: interesting & set(WORD.findall(t.read(path))) for path in t.users}
        rows = [(m, t.closure[m["name"]], set().union(*(pattern[p] for p in t.closure[m["name"]])))
                for m in t.modules]
        rows = [(m, paths, link_names, self._groups(m, paths, link_names))
                for m, paths, link_names in rows if link_names]
        self.second = set()                   # (declaring file, identifier): keeps its name
        for m, paths, _, (groups, _, _) in rows:
            for address, idents in groups.items():
                if (m["name"], address) in self.views and len(idents) > 1:
                    first = self._primary(m, paths, idents, self.names[address])
                    for ident in set(idents) - {first}:
                        self.second |= {(p, ident) for p in self._declared(paths, ident)}
        for m, paths, _, found in rows:
            self._module(m, paths, *found)
        self._refuse_clashes()

    def _declared(self, paths, ident):
        key = ident
        if not hasattr(self.tree, "_declares"):
            self.tree._declares = {}
        for p in paths:
            s = self.tree.source(p)
            if ident not in s.words:
                continue
            if (p, key) not in self.tree._declares:
                self.tree._declares[p, key] = any(l.ident == ident for l in s.labels) \
                    or declaration(s.tokens, ident) is not None
            if self.tree._declares[p, key]:
                yield p

    def _groups(self, m, paths, link_names):
        """{listed address: {identifier: link name}} of one module."""
        t = self.tree
        bound = {n: t.lookup(m, n) for n in link_names}
        labels = t.labels(m)
        groups = defaultdict(dict)            # address -> {identifier: link name}
        words = Counter()
        for p in paths:
            words.update(t.source(p).words)
        for n, address in bound.items():
            if address in self.names and n in words and n not in labels:
                groups[address][n] = n
        for ident, links in labels.items():
            for link in links:
                if bound.get(link) in self.names:
                    if len(links) > 1:
                        raise RenameError(f"{m['source']}: {ident} has two link names")
                    groups[bound[link]][ident] = link
        for p in paths:
            for n in t.source(p).asm_words & bound.keys():
                if bound[n] in self.names and n != self.names[bound[n]]:
                    self.affected.add(m["name"])
                    self._put(self.strings, p, n, self.names[bound[n]])
        return groups, labels, words

    def _module(self, m, paths, groups, labels, words):
        t = self.tree
        for address, idents in groups.items():
            self.affected.add(m["name"])
            new = self.names[address]
            if self._settled(m, address, paths, idents, new):
                continue
            if new not in idents and new in words and not any(new in g for g in groups.values()):
                self.clashes.append(f"{m['source']}: {new} already means something else here "
                                    f"(it would become {address:#010x})")
                continue
            mode = self.keep.get((m["name"], address))
            chosen = [i for i in idents
                      if not any((p, i) in self.second for p in self._declared(paths, i))]
            for ident, link in idents.items():
                where = [p for p in paths if ident in t.source(p).words]
                if mode == "old" and ident in chosen:
                    self.defines[m["source"]][new] = ident
                    continue
                for p in where:
                    if ident in chosen:
                        self._put(self.idents, p, ident, new)
                    for label in t.source(p).labels if ident in labels else ():
                        if label.ident == ident:
                            self._put(self.links, p, link, new)
                if ident not in chosen and ident not in labels:
                    for p in self._declared(paths, ident):
                        self._put(self.add_label, p, ident, new)
                if mode == "label" and ident in chosen:
                    for p in where:
                        self._put(self.add_label, p, new, new)
            if mode == "label":
                self.notes.append(f"{m['name']}: {new} keeps an asm label (the name changes the code)")

    def _settled(self, m, address, paths, idents, new):
        """An earlier run already decided this one: a pinned name, or labelled views."""
        pin = re.compile(r"^#define " + new + r" \w+ /\* the old name decides", re.M)
        if any(pin.search(self.tree.read(p)) for p in paths):
            self.settled.add((m["name"], address))
            return True
        return new in idents and all(link == new for link in idents.values())

    def _primary(self, m, paths, idents, new):
        if new in idents:
            return new
        t = self.tree
        in_header = [i for i in idents if any(i in t.source(p).words for p in paths if p.endswith(".h"))]
        pool = in_header or list(idents)
        return max(pool, key=lambda i: (sum(t.source(p).words[i] for p in paths), i))

    def _local_collisions(self):
        for path, changes in self.local.items():
            words = self.tree.source(path).words
            for old, new in list(changes.items()):
                if old not in words:
                    if new not in words:
                        self.notes.append(f"{path}: neither {old} nor {new} is there any more")
                    del changes[old]
                elif new in words or new in self.idents[path].values():
                    raise RenameError(f"{path}: {new} is already used, cannot rename {old} to it")
                self.affected.update(x["name"] for x in self.tree.users[path])

    def _write_sources(self):
        t = self.tree
        paths = {p for table in (self.idents, self.links, self.strings, self.add_label,
                               self.defines, self.local)
                 for p, rows in table.items() if rows}
        self.globals = self.unambiguous()
        old = set(self.globals)
        paths |= {p for p in t.users if old & set(WORD.findall(t.read(p)))}
        for path in sorted(paths):
            text = self.rewrite(path, t.source(path))
            if text != t.read(path):
                self.files[path] = text

    def unambiguous(self):
        """Old names that mean one listed address everywhere: for comments and prose."""
        t, meaning = self.tree, defaultdict(set)
        for table in (t.shared, t.script, *t.supplements.values()):
            for name, row in table.items():
                meaning[name].add(entry_of(*row, t.entries))
        for address, (m, f) in t.owner.items():
            meaning[f["name"]].add(address)
            if len(m["functions"]) == 1:
                meaning[m["name"]].add(address)
        for path, table in self.idents.items():       # C names that only a label binds
            for name, new in table.items():
                meaning[name].add(self.wanted[new])
        return {n: self.names[next(iter(a))] for n, a in meaning.items()
                if len(a) == 1 and next(iter(a)) in self.names and n != self.names[next(iter(a))]
                and re.search(r"[a-z][A-Z]|_|\d", n)}       # not an ordinary English word

    def rewrite(self, path, source):
        """The new text of one file."""
        idents, links = self.idents[path], self.links[path]
        local, labelled = self.local[path], self.add_label[path]
        prose = {**self.globals, **idents, **local}
        tokens = list(source.tokens)
        drop = {}
        for label in source.labels:
            new_link = links.get(source.tokens[label.string][1:-1])
            if new_link is None:
                continue
            kept = new_link if new_link in {v for v in labelled.values()} else None
            if idents.get(label.ident, label.ident) == new_link and kept is None:
                drop[label.first] = label.last
            else:
                tokens[label.string] = f'"{new_link}"'
        if path.endswith((".s", ".inc")):
            return WORD.sub(lambda m: idents.get(m.group(), m.group()), source.text)
        out, i = [], 0
        while i < len(tokens):
            if i in drop:
                while out and out[-1].isspace():
                    out.pop()
                i = drop[i] + 1
                continue
            t = tokens[i]
            if t[0].isalpha() or t[0] == "_":
                t = idents.get(t, local.get(t, t))
            elif t[0] == '"' and path in self.strings and t == source.tokens[i]:
                t = re.sub(r"(?<![\\\w])\w+|(?<=\\[nt])\w+", lambda m: self.strings[path].get(
                    m.group(), m.group()), t)
            elif t.startswith(("/*", "//")):
                t = WORD.sub(lambda m: prose.get(m.group(), m.group()), t)
            out.append(t)
            i += 1
        text = "".join(out)
        for ident, link in labelled.items():
            text = self._insert_label(path, text, ident, link)
        for new, old in self.defines[path].items():
            text = self.after_notice(text, f"#define {new} {old} /* the old name decides the "
                                           "compiler's hash order; see docs/naming.md */\n")
        return text

    @staticmethod
    def after_notice(text, line):
        """Put a line on top, but after an import notice, which must stay first."""
        notice = re.match(r"/\* Imported from .*?\*/\n", text, re.S)
        at = notice.end() if notice else 0
        return text if line in text else text[:at] + line + text[at:]

    def _insert_label(self, path, text, ident, link):
        tokens = TOKEN.findall(text)
        if any(l.ident == ident for l in find_labels(tokens)):
            return text
        at = declaration(tokens, ident)
        if at is None:
            return text                        # only used here; the label is at the declaration
        tokens.insert(at, f' __asm__("{link}")')
        return "".join(tokens)

    def _write_bindings(self):
        """Rename in the binding files; merge names of one address; drop unused old ones."""
        t, new_source = self.tree, {}

        def words(path):                       # link names a file still uses
            if path not in new_source:
                new_source[path] = set(WORD.findall(self.files.get(path, t.read(path))))
            return new_source[path]
        in_shared = {entry_of(*row, t.entries) for n, row in t.shared.items()} & set(self.names)
        still = Counter()
        old_shared = {n for n, row in t.shared.items()
                      if entry_of(*row, t.entries) in self.names
                      and n != self.names[entry_of(*row, t.entries)]}
        for path in t.users:
            for n in old_shared & words(path):
                still[n] += 1
        # a comment may still mention one: only code counts
        kept_shared = {n for n in still if any(
            n in Source(self.files.get(p, t.read(p))).words or f'"{n}"' in self.files.get(p, t.read(p))
            for p in t.users if n in words(p))}
        self.files[SHARED] = self._bindings_text(t.read(SHARED), kept_shared, set(), True)
        script = []
        for line in t.read(SCRIPT).splitlines(keepends=True):
            bound = objects.SCRIPT_BINDING.match(line)
            address = entry_of(*t.script[bound[1]], t.entries) if bound else None
            if address not in self.names:
                script.append(line)
                continue
            new, live = self.names[address], any(
                self._live(m, bound[1], words(m["source"]) | {bound[1]}) for m in t.modules)
            if live and bound[1] != new:
                script.append(line)
            if address not in t.entries:       # code belongs in the Thumb symbol file
                line = f"{new} = {bound[2]};\n"
                if line not in script:
                    script.append(line)
            elif address not in in_shared:
                raise RenameError(f"{bound[1]}: bind it in {SHARED} first")
        self.files[SCRIPT] = "".join(script)
        self.retired = old_shared - kept_shared
        users = defaultdict(list)
        for m in t.modules:
            if m.get("external_symbol_supplement"):
                users[m["external_symbol_supplement"]].append(m)
        for path, rows in t.supplements.items():
            if not any(entry_of(*r, t.entries) in self.names for r in rows.values()):
                continue
            kept, from_shared = set(), None
            for m in users[path]:
                used = set().union(*(words(p) for p in t.closure[m["name"]]))
                kept |= {n for n, r in rows.items() if entry_of(*r, t.entries) in self.names
                         and n != self.names[entry_of(*r, t.entries)] and self._live(m, n, used)}
                reach = set() if not m.get("external_symbols", True) else {
                    self.names[a] for a in in_shared if t.owner.get(a, (None,))[0] is not m}
                from_shared = reach if from_shared is None else from_shared & reach
            self.files[path] = self._bindings_text(t.read(path), kept, from_shared or set(), False)
        for path in [p for p, text in self.files.items() if text == t.read(p)]:
            del self.files[path]

    def bindings(self, path):
        """New bindings of a file, parsed once."""
        if not hasattr(self, "_parsed"):
            self._parsed = {}
        if path not in self._parsed:
            self._parsed[path] = objects.parse_bindings(self.files.get(path, self.tree.read(path)))
        return self._parsed[path]

    def _live(self, m, name, used):
        if name not in used:
            return False
        for p in self.tree.closure[m["name"]]:
            text = self.files.get(p, self.tree.read(p))
            if name in text and (name in Source(text).words or f'"{name}"' in text):
                return True
        return False

    def _bindings_text(self, text, kept, elsewhere, guarded):
        """kept: old names that must stay; elsewhere: new names another file binds."""
        t, done, out = self.tree, set(), []
        lines = text.splitlines(keepends=True)
        value = {n: entry_of(*row, t.entries) for n, row in objects.parse_bindings(text).items()}
        i = 0
        while i < len(lines):
            block = [lines[i]]
            guard = guarded and re.match(r"\s*\.ifndef\s+\w+", lines[i])
            if guard:
                while not lines[i].strip().startswith(".endif"):
                    i += 1
                    block.append(lines[i])
            elif re.match(r"\s*\.global\s", lines[i]) and i + 1 < len(lines):
                i += 1
                block.append(lines[i])
            i += 1
            whole = "".join(block)
            bound = objects.BINDING.findall(whole)
            if len(bound) != 1 or value.get(bound[0][1]) not in self.names:
                out.append(whole)
                continue
            kind, old, number = bound[0]
            address = value[old]
            new = self.names[address]
            if t.entries.get(address) == "thumb":
                kind, number = "thumb_set", f"{address | 1:#010x}"
            if old in kept:
                out.append(whole)
            if new in done or new in elsewhere:
                continue
            done.add(new)
            body = f".global {new}\n.{kind} {new}, {number}\n"
            out.append(f".ifndef OMIT_{new}\n{body}.endif\n" if guarded else body)
        return "".join(out)
