# Movable-code build

The [exact build](build-completed-sources.md) compiles each module alone at its
original address. It proves the source is right, but a function that grows by one
byte overwrites the next one. `tools/build_shiftable.py` links all selected
modules together instead, so any function may change size and every reference to
it follows. The resources (graphics, text, maps, sound: about 15 MB) keep their
original addresses and still come from your own ROM.

It is an additional build. The exact build stays the reference and is unchanged.

To make a mod, start with [Making a mod](modding.md); it uses this build and keeps
your checkout clean. This page is about the build itself.

## Build a modified ROM

Prerequisites are those of the exact build (pinned agbcc, clang,
`arm-none-eabi` binutils). Edit any selected `src/**/*.c`, then:

```sh
python3 tools/build_shiftable.py \
  --input /absolute/private/path/ffta-us.gba \
  --output /absolute/private/output/modified.gba \
  --elf /absolute/private/output/modified.elf \
  --report /absolute/private/output/report.json
```

Objects are cached in `build/shiftable/`. The first build takes a few minutes;
later ones recompile only what changed and take about ten seconds. The ELF has
the real function names at their new addresses, for a debugger. All outputs hold
retail data, so the tool refuses to write them inside the checkout.

Options:

| Option | Effect |
| --- | --- |
| `--layout retail` | Original addresses. With unmodified source the result must equal the retail ROM, or the build fails. |
| `--layout moved` (default) | Code goes to the free cartridge space. |
| `--shift N` | Distance to move by. Default `0xA40000`. |
| `--random-padding SEED`, `--max-padding N` | Test build: random gaps between functions. |
| `--add FILE` | Added modules, see below. |
| `--address-map FILE` | `retail new size` per module, to compare memory dumps. |

### Add a function

Write a `.c` file and list it in a JSON file passed with `--add`:

```json
[{"name": "MyFeature", "source": "src/mods/my_feature.c"}]
```

Call it by name from any edited source. An added module can call retail functions
by the names in `asm/external_thumb_symbols.s` or by their own names in the
source, and may have an `external_symbol_supplement` like any other module.
Constant data is supported: the module's `.rodata` is placed after its code.

## Where the code goes

| ROM offset | Content in the moved layout |
| --- | --- |
| `0x000000`-`0x000254` | Cartridge header and start-up code, fixed |
| `0x000254`-`0x14942C` | Old code range: filled with a trap pattern |
| `0x005088`-`0x0051C4` | Exception: two position-independent ARM routines not yet built from source, kept |
| `0x14942C`-`0xA3991C` | Resources, and two blocks of code that runs from IWRAM, fixed |
| `0xA40254` onwards | All other code, 1.35 MB, in the original order |
| up to `0xFE0000` | Free: about 4.3 MB of growth |
| `0xFE0000`-`0x1000000` | Debug monitor of the development cartridge, fixed |

The trap word `0xE7FFDEFE` is undefined both as ARM and as Thumb code, at either
halfword. A reference that was missed therefore stops the game at once instead of
quietly running an old copy of the function.

**Is the free space really free?** `0xA3991C`-`0xFE0000` is 5,924,580 bytes of
`0xFF` in the retail ROM. The only reference to it in the code is its first
address, the end bound of the IWRAM overlay in `src/unknown/0808f74c.c`. No table
that holds pointers has one into it. Words elsewhere that would fall in the range
if read as pointers sit in sample, graphics and coordinate data.

The original game did read one word of it in the test run below: `0x0BADF408`, a
mirror of ROM offset `0xADF408`. `ReadDecodedGameImage`
converts the records of a save image even when reading it failed, so it uses
leftover memory as indexes ([original bugs](original-bugs.md)). The address can be
anywhere. The moved ROM reads another value there, which is discarded with the
failed read.

## How references are resolved

Nothing is hand-edited per module. Sizes, offsets and names come from
`config/completed-build.json` at build time.

1. Each module is compiled with the exact build's own commands to an object.
2. A name bound to an address (`asm/interfaces/*.s`,
   `asm/external_thumb_symbols.s`, `config/symbols.ld`) is looked up in the module
   map. If the address is code, the reference is redirected to the module that
   defines it; several names for one address become one symbol. If it is a
   resource, RAM or a register, it stays a number.
3. A plain number in a literal pool that equals a function's Thumb entry becomes a
   reference too. These are casts such as `(Callback)0x08017E81` in the C.
4. One linker script places everything. Then the code pointers inside the
   resources are rewritten, and a checker looks for anything still using an old
   address. The build fails if it finds one.

Counts for the current selection (they are in every build report):

| Reference | Count |
| --- | ---: |
| Calls to another module | 33,790 |
| Function pointers through a name | 768 |
| Function pointers written as a number | 110 |
| Inside one module (jump tables, local calls) | 8,742 |
| To a fixed address (resource, RAM, I/O) | 8,272 names |
| To the middle of a module | 6 |
| Literal pool of another module | 1 pair |
| Code pointers inside the resources | 1,020 |

### Code pointers in the resources

[`config/shiftable-code-pointers.json`](../config/shiftable-code-pointers.json)
lists each location and the function it points to, grouped by table, with the
source that reads the table and the reason it is a table. Offsets and names only.
The build checks that each location really holds a function entry before it
changes it.

1,003 of them belong to arrays or records that the source reaches through a named
symbol, with a constant stride and no other content except null entries; an array
ends exactly where the next referenced symbol starts. Five are in the C library's
initialised data. Twelve are read-only copies of literals that agbcc emits and
nothing reads. Two tables use packed 6-byte records (the
menu script and scene script opcodes), so 66 of the pointers are not word aligned.
A scan for aligned words misses those.

The same file lists 192 places that merely look like a code address and are left
alone. They are isolated, have no consumer and no stride, and most are one
pattern: the bytes `05 06 07 08` of a rising sample ramp equal a function entry.
Rewriting such a place would corrupt data, so a new entry needs the same evidence
as the existing ones.

## Limits

- **Start-up code, IWRAM code and the debug monitor are fixed.** They may be
  edited, but not grow. The IWRAM code is copied as one block with a fixed size.
- **New RAM variables are not supported.** A module with initialised or zeroed
  static variables is refused. Place new state by address, as the source does.
- **Six references point into the middle of a hand-written sound or start-up
  routine.** Editing one of those modules is refused with a message: the
  reference has no meaning once the instructions move.
- **`Library42AudioDmaUpdate` reads a literal pool of `M4aMPlayMainAsm`**, three
  functions later, as the original assembly file did. Nothing between them may
  change size.
- **The resources cannot grow or move.** To replace one with something larger,
  put the new data in an added module and change the code that refers to it.
- A modified ROM has other timing. Behaviour that depends on exact cycles can
  differ for that reason alone.

## What was tested

**Static.** `--layout retail` links the same objects with the same script and
gives the retail ROM, SHA-256 `43fc8204...edc19`. That proves every reference was
redirected to the right place, as long as it is a reference the build knows about.
The checker then looks for the unknown ones: literals and `mov`/`lsl` constants in
the old code range, PC-relative accesses that leave their module, and function
entries at any alignment in the resources. It finds none outside the reviewed
list. The source has no other way of building a code address: the only use of the
number `0x08000000` as a base is the jump to the cartridge header.

**Running.** [A comparison tool](../tools/emulator/README.md) runs the retail ROM and
the moved one side by side on mGBA 0.10.5 with the same inputs. It compares the picture of every frame,
all sound samples, and periodically all RAM, video memory and save data, where a
difference is accepted only if it is a code address that maps to its new one. The
moved ROM had random gaps of up to 400 bytes between functions
(`--random-padding 2 --max-padding 400`). mGBA's prefetch model was changed to not
depend on how close two functions are, so that timing is comparable.

Result: about 827,000 frames (3.8 hours of play) with no difference in picture,
sound or save data, and no undefined instruction. The remaining RAM differences
are leftovers: half-overwritten code addresses in unused stack and buffer bytes,
and copies of the trap pattern. Three copies into IWRAM (interrupt handler,
sound mixer, serial routines) use a fixed size and take some bytes of the following function along; those are never run.

The published input scripts repeat most of this: `new-game`, `first-battles`,
`ivalice`, `save-and-load` and `herb-picking` in one run are 378,512 frames, again
with no difference in picture, sound or save data.

Exercised: start-up, intro, title, new game, name entry, three battles (snowball
fight, the first fight in Ivalice, the Herb Picking mission), story scenes
between them, pub, shop, world map, unit, equipment, ability and job menus, save,
load after a reset, and suspending and resuming a battle.

Two more runs covered 99,210 frames each, from start-up to the first fight in
Ivalice. A ROM moved by a constant was again identical in picture and sound. In a
ROM with a really grown function (the text callback dispatcher, calling a new
added function that calls a retail one) the sound was identical and a single frame
differed, as expected when one frame has more work to do.

**Not exercised: more than half of the code.** 2,781 of 5,893 functions ran, and
203 of the 1,020 resource pointers were read. In particular most battle abilities
and effects (7 of 340 standard task definitions, 16 of 200 battle effect
callbacks), the menu state handlers at `0x393918`, link play, and the game after
the first mission were not reached. For those the evidence is static only. Nothing
was tested on a real console.
