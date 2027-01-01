"""Movable-code build: parts that need no ROM. Synthetic objects only."""
import json
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import elf32
import shiftable_link as link
import shiftable_objects as objects

HAVE_BINUTILS = shutil.which("arm-none-eabi-as") and shutil.which("arm-none-eabi-ld")
TABLE = 0x200000            # a pretend resource with a function pointer

# caller: calls callee by name, holds its address as a symbol and as a number.
CALLER = """
.syntax unified
.thumb
.global caller
.thumb_func
caller:
 push {lr}
 bl callee
 ldr r0, =callee
 ldr r1, =0x08001021
 ldr r2, =0x08200000
 pop {r3}
 bx r3
 .align 2
"""
CALLEE = """
.syntax unified
.thumb
.global callee
.thumb_func
callee:
 movs r0, #1
%s
 bx lr
 .align 2, 0
"""


def assemble(source, tmp, name):
    (tmp / (name + ".s")).write_text(source)
    subprocess.run(["arm-none-eabi-as", "-mcpu=arm7tdmi", "-mthumb-interwork",
                    str(tmp / (name + ".s")), "-o", str(tmp / (name + ".o"))], check=True)
    return elf32.read((tmp / (name + ".o")).read_bytes())


class Bindings(unittest.TestCase):
    def test_parse(self):
        rows = objects.parse_bindings(".global A\n.thumb_set A, 0x08001001\n.set B, 0x02000000\n"
                                      ".equ C, 16\n@ .set D, 1\n")
        self.assertEqual(rows, {"A": (0x08001001, True), "B": (0x02000000, False), "C": (16, False)})

    def test_conflict(self):
        with self.assertRaises(ValueError):
            objects.parse_bindings(".set A, 1\n.set A, 2\n")

    def test_cache_inputs_are_relative_to_the_tree(self):
        # A mod builds from a copy of the tree and shares the cache: an absolute
        # path would make it check the unmodified file and reuse the old object.
        self.assertEqual(objects.relative(ROOT / "src/a.c"), "src/a.c")

    def test_every_published_interface_is_understood(self):
        directive = (".set", ".thumb_set", ".equ")
        for path in [ROOT / "asm/external_thumb_symbols.s", *(ROOT / "asm/interfaces").glob("*.s")]:
            text = path.read_text()
            lines = sum(line.strip().startswith(directive) for line in text.splitlines())
            self.assertEqual(len(objects.BINDING.findall(text)), lines, path.name)


class PointerList(unittest.TestCase):
    def setUp(self):
        self.data = json.loads((ROOT / "config/shiftable-code-pointers.json").read_text())

    def test_locations(self):
        listed = [int(o, 16) for t in self.data["tables"] for o in t["pointers"]]
        ignored = [int(o, 16) for g in self.data["coincidences"] for o in g["offsets"]]
        self.assertEqual(len(listed), len(set(listed)))
        self.assertFalse(set(listed) & set(ignored))
        ordered = sorted(listed)
        self.assertTrue(all(b - a >= 4 for a, b in zip(ordered, ordered[1:])))
        modules = objects.load_config()["modules"]
        for offset in ordered:
            self.assertFalse(any(m["offset"] < offset + 4 and offset < m["offset"] + m["size"]
                                 for m in modules), hex(offset))

    def test_every_class_is_justified(self):
        for table in self.data["tables"]:
            self.assertGreater(len(table["evidence"]), 20)
            for path in table["consumers"]:
                self.assertTrue(path.startswith("src/"), path)
        for group in self.data["coincidences"]:
            self.assertGreater(len(group["reason"]), 20)


@unittest.skipUnless(HAVE_BINUTILS, "arm-none-eabi binutils not installed")
class Linking(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.tmp = Path(self.directory.name)

    def tearDown(self):
        self.directory.cleanup()

    def program(self, body="", reference=None):
        caller = link.Module("Caller", 0x1000, 32, assemble(CALLER, self.tmp, "a"),
                             {"functions": [{"name": "caller", "offset": 0x1000}]})
        callee = link.Module("Callee", 0x1020, 4, assemble(CALLEE % body, self.tmp, "b"),
                             {"functions": [{"name": "callee", "offset": 0x1020}]})
        if reference is not None:
            for m in (caller, callee):
                m.edited = not link.masked_equal(m, reference)
        return link.Program([caller, callee],
                            lambda m, name: {"callee": (0x08001021, True)}.get(name))

    def build(self, program, placement):
        out = program.resolve()
        (self.tmp / "o").mkdir(exist_ok=True)
        for name, data in out.items():
            (self.tmp / "o" / name).write_bytes(data)
        script = link.linker_script(program, placement, lambda m: "o/" + m.name)
        (self.tmp / "l.ld").write_text(script)
        subprocess.run(["arm-none-eabi-ld", "-T", "l.ld", "-e", "0", "-o", "out.elf",
                        *("o/" + m.name for m in program.modules)], cwd=self.tmp, check=True)
        return elf32.read((self.tmp / "out.elf").read_bytes())

    def image(self, program, placement, reference):
        linked = self.build(program, placement)
        return link.compose(reference, linked, program, placement, []), linked

    def retail(self):
        blank = bytearray(b"\xff" * 0x1000000)
        struct.pack_into("<I", blank, TABLE, 0x08001021)
        program = self.program()
        image, _ = self.image(program, link.retail_layout(program), blank)
        return bytes(image)

    def test_retail_layout_keeps_every_reference(self):
        rom = self.retail()
        words = struct.unpack_from("<3I", rom, 0x1010)
        self.assertEqual(words, (0x08001021, 0x08001021, 0x08200000))
        self.assertEqual(self.program(reference=rom).by_name["Callee"].edited, False)

    def test_growth_moves_references(self):
        rom = self.retail()
        program = self.program(" adds r0, #1\n" * 9, rom)
        self.assertTrue(program.by_name["Callee"].edited)
        symbol = program.code_symbol(0x08001021, True)
        placement = link.moved_layout(program, seed=7, max_padding=64)
        image, linked = self.image(program, placement, rom)
        link.apply_pointers(image, rom, [(TABLE, "callee", symbol)], program,
                            link.linked_addresses(linked))
        new = placement["Callee"] | 1
        at = placement["Caller"] - link.ROM_BASE + 0x10
        self.assertEqual(struct.unpack_from("<3I", image, at), (new, new, 0x08200000))
        self.assertEqual(struct.unpack_from("<I", image, TABLE)[0], new)
        self.assertEqual(struct.unpack_from("<I", image, 0x1000)[0], link.TRAP)
        self.assertEqual(link.stale_references(image, program, placement, set()), [])

    def test_added_module_is_called_by_name(self):
        rom = self.retail()
        caller = link.Module("Caller", 0x1000, 32,
                             assemble(CALLER.replace("callee", "extra"), self.tmp, "c"),
                             {"functions": [{"name": "caller", "offset": 0x1000}]}, edited=True)
        callee = link.Module("Callee", 0x1020, 4, assemble(CALLEE % "", self.tmp, "b"),
                             {"functions": [{"name": "callee", "offset": 0x1020}]})
        extra = link.Module("Extra", None, 0, assemble(
            (CALLEE % "").replace("callee", "extra"), self.tmp, "x"))
        program = link.Program([caller, callee, extra], lambda m, name: None)
        placement = link.moved_layout(program)
        image, _ = self.image(program, placement, rom)
        at = placement["Caller"] - link.ROM_BASE + 0x10
        self.assertEqual(struct.unpack_from("<2I", image, at),
                         (placement["Extra"] | 1, placement["Callee"] | 1))
        with self.assertRaises(link.LinkError):
            link.retail_layout(program)

    def test_new_ram_variable_is_refused(self):
        program = self.program()
        program.by_name["Callee"].obj = assemble(
            CALLEE % "" + "\n.data\n.word 1\n", self.tmp, "d")
        with self.assertRaises(link.LinkError):
            program.resolve()

    def test_stale_pointer_is_reported(self):
        rom = self.retail()
        program = self.program(reference=rom)
        placement = link.moved_layout(program)
        image, _ = self.image(program, placement, rom)
        rows = link.stale_references(image, program, placement, set())
        self.assertEqual(rows, [("resource pointer", TABLE, 0x08001021)])

    def test_wrong_pointer_location_is_refused(self):
        rom = self.retail()
        program = self.program(reference=rom)
        with self.assertRaises(link.LinkError):
            link.apply_pointers(bytearray(rom), rom, [(TABLE + 4, "callee", "callee")], program,
                                {"callee": 0})

    def test_reference_into_an_edited_function_is_refused(self):
        rom = self.retail()
        program = self.program(" adds r0, #1\n" * 9, rom)
        with self.assertRaises(link.LinkError):
            program.code_symbol(0x08001023, True)

    def test_literal_pool_of_another_function(self):
        text = "\n".join([".syntax unified", ".thumb", ".thumb_func", "caller:",
                          " ldr r0, [pc, #64]", " bx lr", ".align 2, 0"])
        module = link.Module("M", 0x1000, 4, assemble(text, self.tmp, "p"))
        self.assertEqual(link.outside_accesses(module), [(0, 68)])

    def test_layout_limits(self):
        program = self.program()
        with self.assertRaises(link.LinkError):
            link.moved_layout(program, shift=0x1000)
        with self.assertRaises(link.LinkError):
            link.moved_layout(program, shift=link.DEFAULT_SHIFT + 2)


if __name__ == "__main__":
    unittest.main()
