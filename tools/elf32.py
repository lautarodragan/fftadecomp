"""Minimal reader and symbol-table rewriter for ELF32 little-endian ARM files.

Used by tools/build_shiftable.py. Standard library only. It understands exactly
what the GNU assembler and linker produce for this project: one symbol table
and SHT_REL relocation sections. Anything else is rejected, not guessed.
"""
import struct
from dataclasses import dataclass, field

SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB, SHT_RELA, SHT_NOBITS, SHT_REL = 1, 2, 3, 4, 8, 9
SHF_ALLOC = 2
SHN_UNDEF, SHN_ABS, SHN_COMMON = 0, 0xFFF1, 0xFFF2
STB_LOCAL, STB_GLOBAL, STB_WEAK = 0, 1, 2
STT_NOTYPE, STT_OBJECT, STT_FUNC, STT_SECTION, STT_FILE = 0, 1, 2, 3, 4

R_ARM_PC24, R_ARM_ABS32, R_ARM_THM_CALL = 1, 2, 10
R_ARM_CALL, R_ARM_JUMP24, R_ARM_V4BX = 28, 29, 40


@dataclass
class Symbol:
    name: str
    value: int = 0
    size: int = 0
    bind: int = STB_LOCAL
    type: int = STT_NOTYPE
    other: int = 0
    shndx: int = SHN_UNDEF

    @property
    def is_thumb_function(self):
        return self.type == STT_FUNC and bool(self.value & 1)


@dataclass
class Section:
    name: str
    type: int
    flags: int
    addr: int
    offset: int
    size: int
    link: int
    info: int
    addralign: int
    entsize: int
    data: bytes = b""


@dataclass
class Elf:
    header: bytes
    sections: list = field(default_factory=list)
    symbols: list = field(default_factory=list)

    def section(self, name):
        return next((s for s in self.sections if s.name == name), None)

    def section_index(self, name):
        return next((i for i, s in enumerate(self.sections) if s.name == name), None)

    def relocations(self, index):
        """Yield (offset, type, symbol index) for the section numbered index."""
        for s in self.sections:
            if s.type == SHT_RELA:
                raise ValueError("RELA relocations are not used by this target")
            if s.type == SHT_REL and s.info == index:
                for where, info in struct.iter_unpack("<II", s.data):
                    yield where, info & 0xFF, info >> 8


def _string(table, offset):
    return table[offset:table.index(b"\0", offset)].decode()


def read(raw):
    if raw[:6] != b"\x7fELF\x01\x01" or struct.unpack_from("<H", raw, 18)[0] != 40:
        raise ValueError("not an ELF32 little-endian ARM file")
    shoff, = struct.unpack_from("<I", raw, 32)
    entsize, count, strndx = struct.unpack_from("<HHH", raw, 46)
    rows = [struct.unpack_from("<10I", raw, shoff + i * entsize) for i in range(count)]

    def body(row):
        return b"" if row[1] == SHT_NOBITS else raw[row[4]:row[4] + row[5]]

    names = body(rows[strndx])
    elf = Elf(raw[:52])
    for row in rows:
        elf.sections.append(Section(_string(names, row[0]), *row[1:], data=body(row)))
    tables = [s for s in elf.sections if s.type == SHT_SYMTAB]
    if len(tables) > 1:
        raise ValueError("more than one symbol table")
    if tables:
        strings = elf.sections[tables[0].link].data
        for name, value, size, info, other, shndx in struct.iter_unpack("<IIIBBH", tables[0].data):
            elf.symbols.append(Symbol(_string(strings, name), value, size,
                                      info >> 4, info & 15, other, shndx))
    return elf


def write_relocatable(elf, symbols, remap):
    """Serialise elf with a new symbol list.

    ``symbols`` starts with the null symbol; locals are sorted before globals
    here. ``remap`` maps every old symbol index used by a relocation to an index
    into ``symbols``. Section contents are otherwise unchanged.
    """
    if not symbols or symbols[0].name or symbols[0].shndx:
        raise ValueError("the first symbol must be the null symbol")
    order = sorted(range(len(symbols)), key=lambda i: symbols[i].bind != STB_LOCAL)
    place = {old: new for new, old in enumerate(order)}
    first_global = sum(s.bind == STB_LOCAL for s in symbols)

    strings, offsets = bytearray(b"\0"), {"": 0}
    table = bytearray()
    for index in order:
        s = symbols[index]
        if s.name not in offsets:
            offsets[s.name] = len(strings)
            strings += s.name.encode() + b"\0"
        table += struct.pack("<IIIBBH", offsets[s.name], s.value & 0xFFFFFFFF, s.size,
                             s.bind << 4 | s.type, s.other, s.shndx)

    symtab = next(i for i, s in enumerate(elf.sections) if s.type == SHT_SYMTAB)
    strtab = elf.sections[symtab].link
    shstr = struct.unpack_from("<H", elf.header, 50)[0]
    names, name_at = bytearray(), {}
    for s in elf.sections:
        name_at[s.name] = len(names)
        names += s.name.encode() + b"\0"

    out, headers = bytearray(elf.header), []
    for i, s in enumerate(elf.sections):
        data, info = s.data, s.info
        if i == symtab:
            data, info = bytes(table), first_global
        elif i == strtab:
            if strtab == shstr:
                raise ValueError("shared symbol and section string table")
            data = bytes(strings)
        elif i == shstr:
            data = bytes(names)
        elif s.type == SHT_REL:
            data = b"".join(struct.pack("<II", where, place[remap[word >> 8]] << 8 | word & 0xFF)
                            for where, word in struct.iter_unpack("<II", s.data))
        while len(out) % max(s.addralign, 1):
            out.append(0)
        size = s.size if s.type == SHT_NOBITS else len(data)
        headers.append((name_at[s.name], s.type, s.flags, s.addr, len(out) if i else 0, size,
                        s.link, info, s.addralign, s.entsize))
        out += data
    while len(out) % 4:
        out.append(0)
    struct.pack_into("<I", out, 32, len(out))
    for row in headers:
        out += struct.pack("<10I", *row)
    return bytes(out)
