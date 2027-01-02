# Plan: names for everything

The law system was the pilot ([laws](laws.md)). This page divides the rest into
parts that one person or agent can do alone, most useful for mods first. How to name
is in [Names](naming.md).

State on 2027-01-02: 5,804 functions, of which 3,936 still have an address or a batch
number for a name. Most of the others have a name that was given by the shape of the
code and was not reviewed.

## The parts

The parts come from the call graph and from the memory that only one part uses (its
*anchor*). Functions with many callers, such as text output or the property getters,
were left out of the grouping, because they tie everything together. The original
linker kept the functions of one source file together, so a part is a few address
ranges; where a range ends was decided by calls and anchors. Every function is in
exactly one part.

| # | Part | Ranges | Functions, unnamed | Code | Anchor |
| --- | --- | --- | --- | ---: | --- |
| 1 | Units, jobs, items, abilities, missions: the data getters | `080C7B00`-`080D3200` | 407, 91 | 45 K | the tables in the ROM, `gGame.units` |
| 2 | Ability effects, damage, hit chance, status | `0812C800`-`08136000` | 390, 156 | 37 K | `0200F3F0` |
| 3 | Turn order, the computer's decisions, targets | `08091000`-`0809D000`, `080BE000`-`080C7B00` | 360, 169 | 84 K | `020101F8`, `0200F4A8`, `0200F6A0` |
| 4 | Carrying out an action, results, experience | `0809D000`-`080BE000` | 350, 227 | 131 K | `02003830`, `020101F0` |
| 5 | Shop, card trader, prison, and the other town screens | `0804CB00`-`0805A800`, `0806A000`-`08070400` | 262, 208 | 75 K | `0200F428`, `0201F548` |
| 6 | Pub and mission menus, link trades | `0805A800`-`0806A000` | 291, 187 | 65 K | `0200F450`, `0200F44C`, `0200F448` |
| 7 | World map | `08030200`-`0804CB00` | 312, 271 | 114 K | `03002810` |
| 8 | Clan and unit menus: equipment, abilities, jobs | `08070400`-`08091000` | 261, 248 | 132 K | `03002818`, `03002730` |
| 9 | Battle menus, unit windows, prompts | `08020000`-`0802D700` | 362, 261 | 53 K | `0200F438`, `0200F440` |
| 10 | Scene scripts: story, actors, conditions | `0800A200`-`0800B000`, `08121B00`-`0812C800` | 337, 187 | 46 K | `020159CC`, `0200F390`, `02008FF4` |
| 11 | Text, windows, the battle map | `08010C00`-`08020000` | 428, 345 | 60 K | `02007F40`, `0200918C` |
| 12 | Platform: interrupts, DMA, save, sound, link, debug monitor | `08000000`-`0800A200`, `08136000`-`0A000000` | 833, 510 | 121 K | I/O registers, `03003E68` |
| 13 | Animations of abilities: shared helpers and the first half | `0800B000`-`08010C00`, `080D3200`-`080F0000` | 760, 687 | 138 K | `020159C0`, `02009000` |
| 14 | Animations of abilities: second half | `080F0000`-`08121B00` | 399, 387 | 198 K | `0200F430`, tables at `0894xxxx` |

Part 0 is done: laws, `0802D700`-`08030200`.
Part 11 is done: [text and windows](text.md), [the battle map](battle-map.md).

Part 12 is done except for 23 functions: nine small ones that run from RAM and set
fields of a map object (`08A396F8`-`08A398B8`; they need the names of part 11), four
empty ones without a caller, and ten of the libraries that the tool refuses, because a
name is taken by the compiler (`__divsi3` is bound to the unsigned division in one
module), used twice, or bound to an odd address. What is left there is mostly shared types: the link state
(`gLink`), the save screens, the opening and the title have names but still views of
their own. [Engine](engine.md) and [Saves](saves.md) describe the rest.

## Order

1. **Part 1 first, alone or with part 2.** The getters give the fields of `Unit`, and
   of the job, item, ability and mission tables. All other parts read those, so their
   names spread. These are also what most mods change.
2. Parts 2, 3 and 4: rules of battle.
3. Parts 5 to 9, in any order and in parallel. They share little besides part 1.
4. Parts 10 to 12. Libraries in part 12 have public names already (m4a, AGB SDK,
   libgcc), so a good deal is checking.
5. Parts 13 and 14 last. Each animation belongs to an ability, and the task
   definition table says which. Name them from the table by a script,
   `Animate` + the ability, and look only at the shared helpers by hand.

Three or four parts can run at the same time.

## Evidence for each part

| Part | Look at |
| --- | --- |
| 1 | `tools/*_codec.py` (the tables and their field numbers), property numbers in `GetUnitProperty` and its siblings, status screens, community-documented table layouts with a citation |
| 2 | Effect numbers in the ability table; poke an ability in a battle and watch `Unit` |
| 3, 4 | `first-battles` with memory watches; the order of turns on the screen; `JudgeAction` and its callers |
| 5 | The menus' own words; `gLawCards`, `gGame.gil`, `Unit.sentence_battles` |
| 6 | `ivalice` and `herb-picking`; the mission table |
| 7 | The law list screen, `UpdateLawSetAndDay`, `gGame.day`; travel in `herb-picking` |
| 8, 9 | `ivalice` opens all of them; the texts of each row |
| 10 | The script opcode tables in `config/shiftable-code-pointers.json`; scenes in `new-game` |
| 11 | `hello-world` in the history writes through these functions; the codecs of fonts and maps |
| 12 | GBATEK, the AGB SDK names in public decompilations, the save scripts |
| 13, 14 | The pointer tables, the ability names |

## Rules for working in parallel

- One list for each part, `config/names/<part>.csv`. Only its owner edits it.
- `python3 tools/names.py todo START END` prints the work left in a range.
- A name that another part needs: ask its owner, do not add the address twice. The
  tool refuses an address or a name that is in two lists.
- Shared headers are in `include/game/`. Adding a field is a small commit of its own,
  pushed at once. Changing a field's type needs the other users compiled: run
  `names.py apply`, which compiles what depends on the lists, and
  `build_shiftable --layout retail`, which takes a minute and a half.
- Before a push: pull, `names.py apply` again, `names.py verify --exact`, refresh the
  metadata, run the tests. Conflicts in manifests, indexes and files that only the
  renaming touched are solved by taking the other side and applying again.
- Count progress in reviewed names (rows in the lists), not in changed files.

## Names already known to be wrong

Left for the owner of the part, because the right name needs its context.

| Address | Name today | What it does |
| --- | --- | --- |
| `08038524` | `SetMissionItemOccupancy` | Stores an item in a slot and returns the one that was there; the caller stores that back. An exchange, like `ReplaceLawCardAt` |
| `0802D824` | `UpdateRosterProgressFlags` | Clears the red and yellow card marks of all units at the start of a battle, and sets a story flag when certain characters are in prison |
| `0802D934` | `ClearFlaggedRosterStatuses` | If flag 64 is set: takes back the cards of the battle, prison included |
| `080C832C`, `080C8348`, `080C82D8` | `UnitField27HasBit6`, `5`, `3` | Yellow card, red card, in prison (`enum UnitFlag`) |
| `08135890`, `08135984`-`08136028` | various | Title screen (`MODE_TITLE`), like part 12's `src/title/screen/` |
| `08030200`, `08023F00`, `08070414`, `08070604`, `0804C888`, `08070C94` | various | Routines of the game modes 1, 2, 3, 4, 8 and 10 ([engine](engine.md#game-modes)) |
| `080CED5C` | none | No judge in this battle or mission, as in a jagd: then units that are knocked out are lost. `SetUpDialogKind` chooses the page of the mission with it |
