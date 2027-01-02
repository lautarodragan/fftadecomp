# Names

How functions, data, types and files are named, and how to rename them. The names
live in lists, [`config/names/*.csv`](../config/names/), one list per subject. The
lists are the source of truth: `tools/names.py apply` brings the whole tree in line
with them, and can be run again at any time.

## Rename something

1. Add a row to the list of the subject, or start a new list.
2. Run:

   ```sh
   python3 tools/names.py check                      # only the lists, one second
   python3 tools/names.py apply --dry-run            # compiles, shows what would change
   python3 tools/names.py apply
   python3 tools/names.py verify --input ROM --work /outside/the/checkout --exact
   ```

3. Refresh the metadata with the exact build's report, as after any source change
   ([build guide](build-completed-sources.md)).

`python3 tools/names.py find X` tells what is at an address, or what a former name is
called today. X can be an address or any name, old or new.

### The columns

| Column | Content |
| --- | --- |
| `kind` | `function`, `data` (a variable or table with its own address), or `local` (a name used in one file: field, type, constant, variable) |
| `address` | `0x0802DA00`. For `local`: the function whose file is meant, or several, separated by spaces |
| `name` | The name it should have |
| `old` | For `local`: the name to replace. Otherwise filled in by the tool with all former names, so that they stay searchable |
| `file` | Optional, for a function: where its source should be. For `local` in a header: the header |
| `confidence` | `sure`, `likely` or `guess`, see below |
| `evidence` | Why. Say what was observed |

### What `apply` does

One address has many names here: each file chose its own, bound to the address by
`asm/interfaces/`, `asm/external_thumb_symbols.s`, `config/symbols.ld` or an
`__asm__("...")` label. The tool finds what every identifier of every file stands for
and gives all names of a listed address the new one, in C, headers, bindings,
manifests, indexes, `config/shiftable-code-pointers.json`, and comments and documents
that use the old name. It moves files, and puts the address in a comment if the file
does not mention it.

Before it writes anything, it compiles every affected module with both names and
compares bytes and call targets. It writes nothing when a module differs.

It refuses a name that already means something else, in any file. Give the other
thing its own name in the same list, and both are done together.

After a rebase, or when another branch brought old names back: run `apply` again. On a
conflict in a file that only the renaming touched, take the other side and run
`apply`. Never merge manifests and indexes by hand.

### Before a merge from another fork

The lists name things by address, so they fit any tree with this layout. Apply them
to the incoming tree first, and the merge sees the same names and paths on both sides:

```sh
git worktree add ../incoming upstream/main
python3 tools/names.py apply --tree ../incoming
git -C ../incoming commit -am "Apply our names"      # a commit of our own, on top of theirs
git merge ...                                        # that commit
python3 tools/names.py apply                         # names that only now meet
```

Rows for functions that the other tree does not have are skipped with a note.

### Can a name change the code?

In principle. The compiler's GCSE pass hashes the text of symbol names, and the order
of its hash table decides the order of new pseudo registers. In practice no case is
known: with random names of 5 to 22 letters for 3,500 symbols, all 5,261 affected
modules compiled to the same bytes. The tool compares anyway. If a module ever
differs, it tries:

1. the new name with a redundant label, `__asm__("NewName")`, which is hashed with a
   leading `*`;
2. the old symbol, with `#define NewName OldName` on top of the file, so that the
   code reads the same.

What does depend on names is the manifest: twelve modules have a
`compiler_data_policy` with the hash of the compiler's output. The tool updates it.

Symbols that the compiler itself writes (`__divsi3`, `_call_via_r1`, `memcpy`) cannot
be renamed. The tool refuses them.

Two declarations of one address in one file with different types cannot share a
name. The second keeps its own, with a label to the new symbol.

## Rules

| What | Form | Example |
| --- | --- | --- |
| Function | PascalCase, verb first | `GiveCard`, `FindBrokenLaw` |
| Question | `Is`, `Has`, `Can`, or a verb in the third person | `CanOpenLawWindow`, `BreaksTurnEndLaw` |
| State machine called every frame | `Update` + the screen or object | `UpdateBattleLawWindow` |
| One step of an animation | `Step`; what begins it: `Start` | `StepLawWindowOpening` |
| Reads a value, no effect | `Get`, `Find` (may fail), `Count` | `GetBailPrice` |
| Type, `struct` and `enum` | PascalCase noun | `LawViolation`, `RedCardRule` |
| Field, parameter, variable | snake_case | `law_slots`, `judge_points` |
| Constant | UPPER_CASE with the name of its `enum` | `SENTENCE_GIL` |
| Variable or table with an address | `g` + PascalCase | `gLaws`, `gLawWindow` |
| File | snake_case, the function's name | `src/laws/judge/give_card.c` |
| Directory | the subject, as a player would call it | `src/laws/`, `src/laws/prison/` |
| Not understood | `func_0802DA00`, `unknown_c67` (offset in hex), `src/unknown/0802da00.c` | |

- Use the game's words: law, antilaw, judge points, clan, mission, pardon. Look at the
  screen first. Take words from public documentation only for hardware and libraries.
- Say what it does in the game, not how: `CompactLawCards`, not
  `CompactHalfwordArray`.
- One word per thing, everywhere. A *law* has a number, a *card* may be a law card or
  an antilaw card, a *slot* is a place for a law.
- A wrong name is worse than an address. Leave an address when there is nothing to say.
- Functions from a known library keep the library's names (m4a, AGB SDK, libgcc), with
  the source of the name as evidence. Start the evidence with `Public name`, and the
  tool accepts the library's spelling (`m4aSongNumStart`, `__divsi3`).
- Names never come from leaked or proprietary material.

## How certain

| Confidence | Meaning | In the name |
| --- | --- | --- |
| `sure` | The whole function was read, its callers agree, and the meaning comes from something outside the code: text on the screen, a table whose rows have known names, or memory watched in the emulator. Or the function is so simple that its neighbours decide it | |
| `likely` | Read, and callers agree, but nothing outside the code confirms it | |
| `guess` | A hint for the next reader | ends in `_Maybe`, or `_maybe` for a local name |

The tool enforces the last column, so a guess is visible wherever it is used. Use
them sparingly: no name is often better.

Evidence, strongest first:

1. the emulator: poke a value and see it on the screen, or do something and watch
   memory ([tool](../tools/emulator/README.md));
2. data with visible names: the row of a table and the text that the game prints for
   it. Cite the address, do not copy the text;
3. the role in an already named neighbour: caller, callee, or the other user of a
   field;
4. the code alone.

An imported or older name is not evidence. Many were given by the shape of the code
and are wrong in meaning: `BuildSceneSelectionEntryList` sets the laws of the day,
`ConsumeSelectedUnitTemplateRecord` takes a captured monster away.

## Shared types

Each file used to declare its own struct for the same memory. The shared ones are:

| Header | Content |
| --- | --- |
| [`game/state.h`](../include/game/state.h) | `gGame`, the 0x02000000 block, and its last part `gBattle`, 0x02002FC4 |
| [`game/unit.h`](../include/game/unit.h) | `Unit`, 0x108 bytes |
| [`game/settings.h`](../include/game/settings.h) | `Settings`, the options menu |
| [`saves/save.h`](../include/saves/save.h) | `SaveHeader`, slots and sizes of a save |
| [`engine/keys.h`](../include/engine/keys.h) | `gKeys` and the keys |
| [`engine/routines.h`](../include/engine/routines.h) | `RoutineList`, `gMainRoutines`, V-blank jobs |
| [`engine/tasks.h`](../include/engine/tasks.h) | `Task`, `TaskList` |
| [`engine/heap.h`](../include/engine/heap.h) | `Heap` |
| [`engine/game_mode.h`](../include/engine/game_mode.h) | `enum GameMode` |
| [`engine/system.h`](../include/engine/system.h) | `gSystem` |
| [`graphics/dma.h`](../include/graphics/dma.h) | DMA queue and H-blank DMA |
| [`graphics/palette_effects.h`](../include/graphics/palette_effects.h) | fades |
| [`link/link.h`](../include/link/link.h) | `gLink`, `enum LinkStep`, packets |
| [`sound/sound.h`](../include/sound/sound.h) | music and sounds |
| [`laws/law.h`](../include/laws/law.h) | `Law`, `LawViolation`, `gLaws`, `gDayLaws` |
| [`laws/law_window.h`](../include/laws/law_window.h) | the object behind `gLawWindow` |
| [`laws/functions.h`](../include/laws/functions.h) | prototypes |
| [`text/text.h`](../include/text/text.h) | codes of a text, `TextPen`, `TextLayer`, prototypes |
| [`text/text_context.h`](../include/text/text_context.h), [`text_variables.h`](../include/text/text_variables.h) | `gTextContext`, what the `@%` codes read; names and words |
| [`dialog/dialog.h`](../include/dialog/dialog.h) | `Dialog`, its kinds and states |
| [`text/caption.h`](../include/text/caption.h) | `Caption` |
| [`windows/window.h`](../include/windows/window.h) | `Window`, `List`, `ListCursor`, `Menu` |
| [`graphics/sprite.h`](../include/graphics/sprite.h) | `Sprite` and its animations |
| [`map/map.h`](../include/map/map.h) | `gMapCells`, `gMapGrid`, `gMapView`: cells, camera, marks |
| [`map/map_resource.h`](../include/map/map_resource.h), [`map_runs.h`](../include/map/map_runs.h), [`front_cells.h`](../include/map/front_cells.h) | maps in the ROM |

Use them in a file when you work on it, and compare its bytes
(`tools/quick_match.py`, or `names.py verify`). Add a field only when it is
reviewed, with its offset checked by a `typedef char ...Check` line: the build then
fails if an edit moves it.

About fifty law functions were changed to these headers, all byte-exact. What the
compiled code does depend on:

- **The base.** `gGame.battle.laws`, `gBattle.laws` and a symbol of its own such as
  `gLawViolations` are the same memory but not the same code: one loads
  `0x02000000` and adds, another loads the sum. The headers declare all the bases that
  the original uses. If one does not match, try the others.
- **A base in the middle.** `RestockCardTrader` loads the address of `law_set` and
  reaches the card trader's stock from it. No member of `gGame` gives that; the file
  keeps a small local view and says so.
- **One variable for each use of a pointer.** `OpenLawWindowBeforeBattle` needs
  `window`, `placed` and `configured`, which hold the same value. Reusing one variable
  gives other registers.
- **Types of parameters and results.** A caller that sees `u32` where the function
  returns `u8` lacks the extension, or the reverse. With one shared prototype, either
  the prototype or the caller was wrong: `GetSentenceSeverity` had to return `u8`.
- **Widths of fields.** `(u8)window->x` where the original reads one byte of a 16-bit
  field is correct and matches.

A field that is a bit-field for one reader and a byte for another needs both views;
none was needed so far.
