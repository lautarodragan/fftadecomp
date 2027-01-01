"""Link every selected module together, with movable code and fixed resources.

The pieces used by tools/build_shiftable.py, kept free of file-system policy so
the tests can drive them with synthetic objects:

* Program.resolve: turns each module's private address bindings into references
  to the module that really holds that code, in one symbol namespace;
* layout functions: where each module goes (retail, or moved to free ROM);
* linker_script: one script for one link;
* pointer patching and the stale-reference checker.
"""
import bisect
from dataclasses import dataclass, field
import random
import re
import struct

import elf32
from elf32 import (R_ARM_ABS32, R_ARM_THM_CALL, SHF_ALLOC, SHN_ABS, SHN_UNDEF, STB_GLOBAL,
                   STB_LOCAL, STT_FUNC, STT_NOTYPE, STT_SECTION, Symbol)

ROM_BASE = 0x08000000
R_ARM_THM_JUMP11, R_ARM_THM_JUMP8 = 102, 103
RELOCATIONS = {R_ARM_ABS32, R_ARM_THM_CALL, R_ARM_THM_JUMP11, R_ARM_THM_JUMP8,
               elf32.R_ARM_CALL, elf32.R_ARM_JUMP24, elf32.R_ARM_PC24, elf32.R_ARM_V4BX}
SHORT_BRANCHES = {R_ARM_THM_JUMP11, R_ARM_THM_JUMP8}

# Undefined in both states: Thumb 0xDEFE (udf) at a word address, and 0xE7FF
# (branch to the next halfword, which is 0xDEFE) at the other halfword; as an
# ARM word 0xE7FFDEFE is also permanently undefined.
TRAP = 0xE7FFDEFE

# ROM offsets of the code that may move: everything between the start-up code
# (the cartridge header branches to it) and the first resource.
MOVABLE_START, MOVABLE_END = 0x254, 0x14942C
# 0xFF fill of the retail cartridge between the last resource and the debug
# monitor; see docs/shiftable-build.md for the evidence that nothing reads it.
FREE_START, FREE_END = 0xA3991C, 0xFE0000
# Keeping the shift a multiple of 128 KiB keeps the cartridge bus timing (a
# burst is broken at every 128 KiB boundary).
DEFAULT_SHIFT = 0xA40000


class LinkError(Exception):
    pass


@dataclass
class Module:
    name: str
    offset: int                    # retail ROM offset, None for added modules
    size: int                      # retail size, 0 for added modules
    obj: object                    # elf32.Elf
    config: dict = field(default_factory=dict)
    link_address: int = None       # run address when it differs from the ROM address
    edited: bool = False
    aliases: dict = field(default_factory=dict)   # (offset, thumb) -> exported name

    @property
    def text(self):
        return self.obj.sections[self.obj.section_index(".text")]

    @property
    def movable(self):
        return self.offset is None or MOVABLE_START <= self.offset < MOVABLE_END


def masked_equal(module, reference):
    """Does the object hold the retail bytes, apart from its relocation sites?"""
    text, index = module.text.data, module.obj.section_index(".text")
    size = module.size
    if len(text) < size or len(text) - size >= 4 or any(
            s.flags & SHF_ALLOC and s.size and s.name != ".text" for s in module.obj.sections):
        return False
    mine, retail = bytearray(text[:size]), bytearray(reference[module.offset:module.offset + size])
    for where, kind, _ in module.obj.relocations(index):
        width = {R_ARM_THM_JUMP11: 2, R_ARM_THM_JUMP8: 2, elf32.R_ARM_V4BX: 0}.get(kind, 4)
        mine[where:where + width] = retail[where:where + width] = bytes(width)
    return mine == retail


def code_states(elf, index):
    """Sorted [(offset, 't'|'a'|'d')] from the ARM mapping symbols."""
    return sorted((s.value, s.name[1]) for s in elf.symbols
                  if s.shndx == index and re.fullmatch(r"\$[tad](\..*)?", s.name))


def state_at(states, offset):
    place = bisect.bisect_right(states, (offset, "~")) - 1
    return states[place][1] if place >= 0 else "d"


def outside_accesses(module):
    """[(offset, target)] of PC-relative instructions that leave their module.

    The assembler resolved these itself, so no relocation follows a move. One
    hand-written sound routine reads a literal pool of the next function."""
    index = module.obj.section_index(".text")
    data, states = module.text.data, code_states(module.obj, index)
    relocated = {w for w, _, _ in module.obj.relocations(index)}
    rows, where = [], 0
    while where + 2 <= len(data):
        state, target, width = state_at(states, where), None, 2
        if state == "t":
            half, = struct.unpack_from("<H", data, where)
            if half >> 11 in (9, 20):                                  # ldr/adr rD, [pc]
                target = (where + 4 & ~3) + (half & 255) * 4
            elif half >> 12 == 13 and half >> 8 & 15 < 14:             # b<cond>
                target = where + 4 + ((half & 255 ^ 128) - 128) * 2
            elif half >> 11 == 28:                                     # b
                target = where + 4 + ((half & 0x7FF ^ 0x400) - 0x400) * 2
            elif half >> 11 == 30 and where + 4 <= len(data):          # bl
                low, = struct.unpack_from("<H", data, where + 2)
                target = where + 4 + ((half & 0x7FF ^ 0x400) - 0x400 << 12) + (low & 0x7FF) * 2
                width = 4
        elif state == "a" and where % 4 == 0 and where + 4 <= len(data):
            word, = struct.unpack_from("<I", data, where)
            width = 4
            if word & 0x0F7F0000 == 0x051F0000:                        # ldr rD, [pc, #n]
                target = where + 8 + (word & 0xFFF) * (1 if word & 0x800000 else -1)
            elif word & 0x0E000000 == 0x0A000000:                      # b, bl
                target = where + 8 + ((word & 0xFFFFFF ^ 0x800000) - 0x800000) * 4
        if target is not None and where not in relocated and not 0 <= target < len(data):
            rows.append((where, target))
        where += width
    return rows


class Program:
    def __init__(self, modules, lookup):
        """lookup(module, name) -> (address, is_thumb) | None: retail bindings."""
        self.modules = sorted(modules, key=lambda m: (m.offset is None, m.offset or 0))
        self.lookup = lookup
        self.retail = [m for m in self.modules if m.offset is not None]
        self.starts = [m.offset for m in self.retail]
        self.by_name = {m.name: m for m in self.modules}
        self.counts = {}
        self.numeric = []          # code addresses written as plain numbers
        self.interior = []         # references to the middle of a function
        self.glued = []            # module pairs joined by a short branch
        self.rigid = []            # pairs whose retail distance is part of the code
        self.exported = {}         # final global name -> (module, offset, thumb)
        self.definitions = {}      # source-level function name -> [(module, symbol)]
        self._entries()
        self.relocated = {}

    def count(self, key):
        self.counts[key] = self.counts.get(key, 0) + 1

    def module_at(self, offset):
        place = bisect.bisect_right(self.starts, offset) - 1
        if place >= 0 and offset < self.starts[place] + self.retail[place].size:
            return self.retail[place]
        return None

    def _entries(self):
        """Map retail entry offsets to object symbols, by name for edited modules."""
        self.entries = {}
        for m in self.modules:
            index = m.obj.section_index(".text")
            symbols = {s.name: s for s in m.obj.symbols
                       if s.shndx == index and s.type == STT_FUNC}
            for name, s in symbols.items():
                if s.bind != STB_LOCAL:
                    self.definitions.setdefault(name, []).append((m, s))
            if m.offset is None:
                continue
            named = set()
            for function in m.config.get("functions", []):
                link = function.get("link_symbol", m.config.get("link_symbol", function["name"]))
                s = symbols.get(link)
                if s is not None:
                    self.entries[function["offset"]] = (m, s)
                    named.add(link)
            if not m.edited:
                for name, s in symbols.items():
                    self.entries.setdefault(m.offset + (s.value & ~1), (m, s))

    def export(self, module, offset, thumb, label):
        """Give module+offset a global name and return it."""
        key = (offset, thumb)
        if key not in module.aliases:
            name = label
            if self.exported.get(name, (module, offset, thumb)) != (module, offset, thumb):
                name = f"{label}__{module.name}"
            if name in self.exported:
                raise LinkError("cannot name " + name)
            self.exported[name] = (module, offset, thumb)
            module.aliases[key] = name
        return module.aliases[key]

    def code_symbol(self, address, thumb):
        """Global name for a retail code address, or None if it is not code.

        ``thumb`` is the symbol attribute: the linker sets bit 0 itself. An odd
        address without the attribute keeps bit 0 as part of the value."""
        offset = (address & ~1) - ROM_BASE
        m = self.module_at(offset)
        if m is None or m.link_address is not None:
            return None            # the latter runs elsewhere and never moves
        found = self.entries.get(offset)
        if found is not None:
            _, s = found
            want = thumb or bool(address & 1)
            if want and not s.value & 1:
                raise LinkError(f"{s.name}: Thumb reference to ARM code")
            suffix = "" if want else "__even"
            unique = len(self.definitions.get(s.name, [])) == 1
            label = s.name if unique else f"{s.name}__{address & ~1:08x}"
            return self.export(m, s.value & ~1, want, label + suffix)
        inside = offset - m.offset
        if m.edited:
            raise LinkError(f"{m.name} was edited, but other code refers to its offset {inside:#x} "
                            f"(retail {address:#010x}), which is not a function entry")
        state = state_at(code_states(m.obj, m.obj.section_index(".text")), inside)
        is_code = thumb or (address & 1 and state == "t")
        self.interior.append((address, m.name, inside))
        return self.export(m, inside, bool(is_code), f"{m.name}__plus_{inside:x}"
                           + ("" if is_code else "__data"))

    def resolve(self):
        """Rewrite every object's symbols. Returns {module name: object bytes}."""
        plans = []
        for m in self.modules:
            plans.append(self._plan(m))
        for m, symbols, remap, bare in plans:
            self.relocated[m.name] = self._emit(m, symbols, remap, bare)
        return self.relocated

    def _plan(self, m):
        elf = m.obj
        text_index = elf.section_index(".text")
        symbols = [Symbol("")]
        remap = {0: 0}
        imported = {}

        def external(name):
            if name not in imported:
                imported[name] = len(symbols)
                symbols.append(Symbol(name, bind=STB_GLOBAL))
            return imported[name]

        def absolute(label, value, thumb):
            symbols.append(Symbol(label, value & ~1 | (1 if thumb or value & 1 else 0),
                                  type=STT_FUNC if thumb else STT_NOTYPE, shndx=SHN_ABS))
            return len(symbols) - 1

        calls = {}
        for index, section in enumerate(elf.sections):
            if section.flags & SHF_ALLOC and section.size and section.name not in (".text", ".rodata"):
                raise LinkError(f"{m.name}: {section.name} is not supported "
                                "(new initialised or zeroed RAM variables)")
            for where, kind, target in elf.relocations(index):
                if kind not in RELOCATIONS:
                    raise LinkError(f"{m.name}: unsupported relocation type {kind}")
                calls.setdefault(target, []).append((index, where, kind))

        for number, s in enumerate(elf.symbols):
            if number == 0:
                continue
            uses = calls.get(number, [])
            value = None
            if s.shndx == SHN_UNDEF:
                if not uses:
                    continue
                value = self.lookup(m, s.name)
                if value is None:
                    remap[number] = external(self._by_source_name(m, s.name))
                    self.count("new symbol")
                    continue
            elif s.shndx == SHN_ABS and s.type != 4:
                value = (s.value, s.type == STT_FUNC)
            if value is None:
                remap[number] = len(symbols)
                symbols.append(Symbol(s.name, s.value, s.size, STB_LOCAL, s.type, s.other, s.shndx))
                if s.shndx == text_index and uses:
                    for _ in uses:
                        self.count("same module")
                continue
            address, thumb = value
            name = None
            if ROM_BASE <= address < ROM_BASE + 0x1000000:
                name = self.code_symbol(address, thumb or any(
                    k in (R_ARM_THM_CALL, *SHORT_BRANCHES) for _, _, k in uses))
            if name is None:
                remap[number] = absolute(s.name, address, thumb)
                self.count("fixed address" if uses else "unused binding")
                continue
            target = self.exported[name][0]
            remap[number] = external(name)
            for index, where, kind in uses:
                self.count("code call" if kind != R_ARM_ABS32 else "code pointer (symbol)")
                addend = struct.unpack_from("<I", elf.sections[index].data, where)[0]
                if kind == R_ARM_ABS32 and addend:
                    raise LinkError(f"{m.name}: {s.name}{addend:+#x} leaves the symbol's start")
                if kind in SHORT_BRANCHES:
                    self.glued.append((m.name, target.name))

        # Code addresses written as plain numbers in the C. Only an exact Thumb
        # entry in a data word of the module counts; anything else that lands in
        # code is reported by check_numbers().
        for where, target in outside_accesses(m):
            other = self.module_at(m.offset + target) if m.offset is not None and not m.edited else None
            if other is None or m.link_address is not None:
                raise LinkError(f"{m.name}+{where:#x}: PC-relative access outside the module")
            self.rigid.append((m.name, other.name))
            self.count("PC-relative, other module")
        bare = []
        used = {w for w, _, _ in elf.relocations(text_index)}
        states = code_states(elf, text_index)
        for where in range(0, len(m.text.data) - 3, 4):
            word, = struct.unpack_from("<I", m.text.data, where)
            if where in used or not word & 1 or state_at(states, where) != "d":
                continue
            if (word & ~1) - ROM_BASE in self.entries:
                name = self.code_symbol(word, True)
                bare.append((where, external(name)))
                self.numeric.append((m.name, where, name))
                self.count("code pointer (number)")
        return m, symbols, remap, bare

    def _by_source_name(self, m, name):
        rows = self.definitions.get(name, [])
        added = [r for r in rows if r[0].offset is None]
        rows = added or rows
        if len(rows) != 1:
            raise LinkError(f"{m.name}: {name} is " + ("undefined" if not rows else "ambiguous"))
        target, s = rows[0]
        return self.export(target, s.value & ~1, bool(s.value & 1), name)

    def _emit(self, m, symbols, remap, bare):
        elf = m.obj
        index = elf.section_index(".text")
        for (offset, thumb), name in m.aliases.items():
            symbols.append(Symbol(name, offset | (1 if thumb else 0), 0, STB_GLOBAL,
                                  STT_FUNC if thumb else STT_NOTYPE, 0, index))
        text = bytearray(m.text.data)
        if m.offset is not None and not m.edited and len(text) > m.size:
            # The assembler aligned the section with a Thumb nop; retail has zeros.
            if text[m.size:] == b"\xc0\x46":
                text[m.size:] = bytes(2)
        rel = next((s for s in elf.sections if s.type == elf32.SHT_REL and s.info == index), None)
        if bare:
            if rel is None:
                raise LinkError(m.name + ": numeric code address in an object without relocations")
            offset = len(remap) + len(elf.symbols)
            for where, symbol in bare:
                text[where:where + 4] = bytes(4)
                offset += 1
                remap[offset] = symbol
                rel.data += struct.pack("<II", where, offset << 8 | R_ARM_ABS32)
        m.text.data = bytes(text)
        return elf32.write_relocatable(elf, symbols, remap)


# --- layout ---------------------------------------------------------------

def retail_layout(program):
    if any(m.offset is None for m in program.modules):
        raise LinkError("added modules need the moved layout")
    for m, following in zip(program.retail, program.retail[1:]):
        if m.edited and m.offset + span(m) > following.offset:
            raise LinkError(f"{m.name} no longer fits at its original address; "
                            "use the moved layout")
    return {m.name: ROM_BASE + m.offset for m in program.modules}


def span(module):
    total = 0
    for s in module.obj.sections:
        if s.flags & SHF_ALLOC and s.size:
            total = (total + 3 & ~3) + s.size
    return total + 3 & ~3


def moved_layout(program, shift=DEFAULT_SHIFT, seed=None, max_padding=64):
    """Movable modules go to retail address + shift, keeping retail spacing when
    nothing changed size. With a seed, random word-aligned padding precedes each
    module. Modules joined by a short branch stay next to each other."""
    start, end = ROM_BASE + FREE_START, ROM_BASE + FREE_END
    if shift % 4:
        raise LinkError("the shift must be a multiple of 4")
    order = [m for m in program.modules if m.movable]
    place = {m.name: i for i, m in enumerate(order)}
    joined = set()
    for a, b in program.glued + program.rigid:
        low, high = sorted((place[a], place[b]))
        joined.update(range(low + 1, high + 1))
    rng = random.Random(seed)
    cursor, slack, result = None, 0, {}
    for i, m in enumerate(order):
        if m.offset is not None and cursor is None:
            cursor = ROM_BASE + m.offset + shift
        if seed is not None and i not in joined:
            cursor += 4 * rng.randint(0, max_padding // 4)
        result[m.name] = cursor
        cursor += span(m)
        following = order[i + 1] if i + 1 < len(order) else None
        if following is not None and following.offset is not None and not m.edited:
            # Retail gaps that are not plain alignment stay (retained bytes).
            cursor += following.offset - (m.offset + m.size + 3 & ~3)
    if min(result.values()) < start or cursor > end:
        raise LinkError(f"moved code {min(result.values()):#x}-{cursor:#x} "
                        f"does not fit the free ROM {start:#x}-{end:#x}")
    for a, b in program.rigid:
        distance = program.by_name[b].offset - program.by_name[a].offset
        if result[b] - result[a] != distance:
            raise LinkError(f"{a} reads the literal pool of {b}: no function from one to the "
                            "other may change size")
    for m in program.modules:
        if not m.movable:
            result[m.name] = ROM_BASE + m.offset
            if m.edited and span(m) > (m.size + 3 & ~3):
                raise LinkError(f"{m.name} runs at a fixed address and has no room to grow")
    return result


def linker_script(program, placement, filename):
    lines = ["/* Generated by tools/build_shiftable.py */", "OUTPUT_ARCH(arm)", "SECTIONS", "{"]
    moving = sorted((m for m in program.modules if m.movable), key=lambda m: placement[m.name])
    if moving:
        origin = placement[moving[0].name]
        lines += [f"  .code {origin:#x} : AT({origin:#x})", "  {"]
        for m in moving:
            lines += [f"    . = {placement[m.name] - origin:#x};",
                      f'    "{filename(m)}"(.text) "{filename(m)}"(.rodata)']
        # A ">2-byte" hexadecimal fill is a byte sequence, not a number.
        lines += ["  } =0x" + struct.pack("<I", TRAP).hex()]
    for m in program.modules:
        if not m.movable:
            load = placement[m.name]
            lines += [f"  .fixed_{load:08x} {m.link_address or load:#x} : AT({load:#x}) "
                      f'{{ "{filename(m)}"(.text) "{filename(m)}"(.rodata) }}']
    lines += ["  /DISCARD/ : { *(.comment) *(.ARM.attributes) *(.data) *(.bss) }", "}", ""]
    return "\n".join(lines)


# --- image ----------------------------------------------------------------

def compose(reference, linked, program, placement, retained):
    """Overlay the linked sections on the retail resources. The retail code
    range is filled with traps first, so nothing there comes from the ROM
    except the listed retained ranges."""
    image = bytearray(reference)
    image[MOVABLE_START:MOVABLE_END] = struct.pack("<I", TRAP) * ((MOVABLE_END - MOVABLE_START) // 4)
    for m in program.retail:
        if not m.movable:
            image[m.offset:m.offset + m.size] = bytes(m.size)
    for s in linked.sections:
        if not s.flags & SHF_ALLOC or not s.size:
            continue
        if s.name == ".code":
            offset = s.addr - ROM_BASE
        elif s.name.startswith(".fixed_"):
            offset = int(s.name[7:], 16) - ROM_BASE
        else:
            raise LinkError("unexpected linked section " + s.name)
        image[offset:offset + s.size] = s.data
    for begin, end in retained:
        if any(m.offset < end and begin < m.offset + m.size for m in program.retail):
            raise LinkError(f"retained range {begin:#x}-{end:#x} overlaps a module")
        image[begin:end] = reference[begin:end]
    return image


def linked_addresses(linked):
    return {s.name: s.value for s in linked.symbols if s.bind == STB_GLOBAL and s.shndx != SHN_UNDEF}


def apply_pointers(image, reference, pointers, program, addresses):
    """Rewrite the listed code pointers inside the resources.

    Every location must hold the retail entry of the named function, so a wrong
    or outdated row fails instead of corrupting data."""
    changed = 0
    for offset, name, symbol in pointers:
        word, = struct.unpack_from("<I", reference, offset)
        found = program.entries.get((word & ~1) - ROM_BASE)
        if found is None or not word & 1 or not ROM_BASE <= word < ROM_BASE + len(reference):
            raise LinkError(f"{offset:#x}: listed as a pointer to {name}, but is not a code pointer")
        struct.pack_into("<I", image, offset, addresses[symbol] | 1)
        changed += 1
    return changed


def stale_references(image, program, placement, skip, retained=()):
    """Look for references that still use retail code addresses.

    Returns rows (kind, location, value). ``skip`` holds the reviewed offsets in
    the resources whose bytes merely look like an entry address."""
    def old_code(value):
        return low <= value < high and not any(
            a <= value - ROM_BASE < b for a, b in retained)

    rows = []
    low, high = ROM_BASE + MOVABLE_START, ROM_BASE + MOVABLE_END
    built = []
    for m in program.modules:
        index = m.obj.section_index(".text")
        states, begin = code_states(m.obj, index), placement[m.name] - ROM_BASE
        size = len(m.text.data)
        built.append((begin, begin + size))
        constant = {}
        for where in range(0, size - 1, 2):
            state = state_at(states, where)
            if state == "d" and where % 4 == 0 and where + 4 <= size:
                word, = struct.unpack_from("<I", image, begin + where)
                if old_code(word):
                    rows.append(("code literal", begin + where, word))
            elif state == "t":
                # mov rD,#imm8 ; lsl rD,rD,#n can also build a code address.
                half, = struct.unpack_from("<H", image, begin + where)
                if half >> 11 == 4:
                    constant[half >> 8 & 7] = (where, half & 255)
                elif half >> 11 == 0 and half & 7 == half >> 3 & 7 and half & 7 in constant:
                    value = constant[half & 7][1] << (half >> 6 & 31) & 0xFFFFFFFF
                    if old_code(value) and begin + where not in skip:
                        rows.append(("mov/lsl constant", begin + where, value))
    built.sort()
    starts = [b for b, _ in built]
    wanted = {ROM_BASE + o + 1 for o, (m, _) in program.entries.items() if m.movable}
    for match in re.finditer(rb"(?=[\x00-\xff]{2}[\x00-\x14]\x08)", bytes(image)):
        offset = match.start()
        word, = struct.unpack_from("<I", image, offset)
        if word not in wanted or offset in skip:
            continue
        place = bisect.bisect_right(starts, offset) - 1
        if place >= 0 and offset < built[place][1]:
            continue
        rows.append(("resource pointer", offset, word))
    return rows
