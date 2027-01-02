# Bugs of the original game, kept on purpose

The goal is C that reproduces the retail ROM byte for byte, so a defect in the
original program stays in the recovered source. Each one is marked
`ORIGINAL BUG` in the code and listed here. Do not fix them in place: a fix
changes the code and the function no longer matches.

An entry needs evidence from the original code that the defect is the game's
own. A reconstruction that only matches by reading an unset variable which the
original does set is a reconstruction error, not an original bug.

## 0x08046A4C, state 5: `preferred` read before it is set

- **Source:** `src/missions/08046a4c.c`, `AdvanceProgressionController`, case 5.
- **What happens:** the state asks 0x08045CF8 for the candidate list and passes
  `&preferred` and `&last`. The callee always writes `last`, but writes
  `preferred` only when an eligible unit has flag 0x400. The caller then tests
  `preferred >= 0` without having set it.
- **When it shows:** the list does not have exactly one candidate, `last` is
  still -1, and no eligible unit has flag 0x400. The test then reads whatever
  was left in that stack slot: a value >= 0 is stored as the chosen index, a
  negative one falls through to the intended random pick.
- **Evidence:** the slot is `sp + 52`. In the whole function the original only
  takes its address for the call (0x08047476) and loads it afterwards
  (0x080474BE); it never stores to it. State 3, the only other state that makes
  this call, does preset its variable to -1.
- **Likely intended code:** `preferred = -1;` before the call. It adds one
  store (`str r7, [sp, #52]`), so the function stops matching (4 instructions
  off as measured by `tools/quick_match.py`).

## 0x080D7B08, phase 0x102: `palette_counts[255]` read past a 17-byte array

- **Source:** `src/graphics/display/080d7b08.c`, `RenderMapTile` (inlined).
- **What happens:** for a 4bpp tile the code looks for the palette used by most
  pixels. The best candidate starts at 255 ("none") and the first comparison is
  `palette_counts[0] > palette_counts[255]`, 238 bytes past the end of the
  array (`sp + 4 + 255`, in the caller's frames).
- **When it shows:** palette 0 to 15 wins only if its count is greater than
  that unrelated byte, until a first candidate is found. A tile can therefore
  keep the value 255, which the caller treats as an empty tile and replaces by
  the fill tile.
- **Evidence:** 0x080D8014 loads 255 into r3, 0x080D8026 takes `sp + 4`, and
  0x080D802A..0x080D802E read `[sp + 4 + r3]` with no range check.
- **Likely intended code:** compare with a separate best count that starts at 0.

## 0x080C50EC: the primary group's centre read when it was not computed

- **Source:** `src/battle/080c50ec.c`, `ChooseBattlePositionFromGroupCentroids`.
- **What happens:** the function averages the positions of two groups, leaving
  out the actor itself. If the secondary group has nobody else it returns at
  once. The same result for the primary group is ignored, and
  `primary_x`/`primary_y` are then read for every tile.
- **When it shows:** the primary group has no member besides the actor. The
  tile distances are then measured from whatever was left in those two stack
  bytes. Whether any caller passes such a group is not established.
- **Evidence:** the bytes are `sp + 2` and `sp + 3`. The original stores to them
  only through the two addresses formed for the average, on the path where the
  group has another member, and loads both unconditionally in the tile loop.
- **Likely intended code:** the same early return as for the secondary group.

## 0x0813B480: the records of a save are converted although reading it failed

- **Source:** `src/saves/flash/load_game.c`, `LoadGame`.
- **What happens:** the function reads a save image into a buffer and keeps the
  result. It then converts the unit references in the buffer from table indexes to
  pointers without looking at the result, which it only returns. If the slot does
  not exist, `ReadSaveSlot` returns 0 before it writes to the
  buffer, so the "indexes" are leftovers of whatever used that memory before. Each
  one is multiplied by 4, added to the unit table and read.
- **When it shows:** nothing is visible; the buffer is discarded with the failed
  read. The reads go to arbitrary addresses, inside or outside the cartridge.
- **Evidence:** the original keeps the result in r10 (0x0813B4A2) and goes straight
  into the loop. Seen with the retail ROM in an emulator when the load menu looks
  for a suspended battle (slot 2) and there is none: the read returns 0 after 229
  instructions, and 0x080CA1E6 then loads from 0x712345A0, and later from
  0x0BADF408, a mirror of unused cartridge space.
- **Likely intended code:** return before the two loops when the result is 0.

## 0x080A39F8: one exit forgets to restore the action, and a missing target is read

- **Source:** `src/unknown/080a39f8.c`, `ResolveActionTargets`.
- **What happens:** the function works with action 0 in place of action 223 and
  writes the original action back into the record before it returns. The exit for
  "modes 4 and 6, a required target, and no target found" returns 0 without doing
  that. Separately, for weapon tag 19 it looks up the unit at the requested tile
  and reads its position at once; only afterwards does it test the result for 0.
- **When it shows:** the record keeps action 0 instead of 223 on that exit.
  Whether a caller uses the action after a result of 0 is not established. In the
  tag 19 case an empty tile makes the code read through address 0; whether any
  caller asks for an empty tile is not established either.
- **Evidence:** 0x080A404A sets the result and jumps to the epilogue, while the
  other exits store `[sp + 868]` to `record + 16` first. The lookup result is
  kept in r10 at 0x080A3C74, read through on both paths, and compared with 0 at
  0x080A3D68.
- **Likely intended code:** the same store on the early exit, and a test of the
  lookup result before its position is read.

## 0x08148498 and three siblings: freeing the last palette effect writes to address 0x24

- **Source:** `src/graphics/palette/stop_palette_effect.c`; the same lines are in
  `FreeFinishedPaletteEffect` (0x081484CC), `StopAllPaletteEffects` (0x08148540) and
  `UpdatePaletteEffects` (0x08147288).
- **What happens:** the effect is taken out of a doubly linked list with
  `next->previous = previous`, without a test that there is a next one.
- **When it shows:** every time the last effect of the list is freed, so after nearly
  every fade. The word goes to 0x24, which is in the BIOS. The console ignores writes
  there, and so do emulators.
- **Likely intended code:** `if (next) next->previous = previous;`.

## 0x080098F4: `StartVBlankJob` returns 0 for the first place and for failure

- **Source:** `src/engine/routines/start_v_blank_job.c`.
- **What happens:** with all four places taken, the job is not started and the result
  is 0, which is also the number of the first place. The caller then waits with
  `IsVBlankJobDone(0)` for somebody else's job.
- **When it shows:** no place in the game is known that starts a fifth job.

## 0x0801DD34: the last address of a scrolling backdrop is counted in bytes

- **Source:** `src/map/backdrop/set_backdrop_range.c`, `SetBackdropRange`.
- **What happens:** the function stores where the last 160 colours begin. A colour
  has two bytes, but the distance, `color_count - 160`, is added to the address
  as bytes.
- **When it shows:** the sky has more than 160 colours, its colours were changed
  by the fade in 0x080E0824, and the camera is at the lower end of the map. Then
  `ScrollBackdrop` takes colours from too high in the sky. With an odd number of
  colours the address is odd as well.
- **Evidence:** `LoadBackdrop` (0x0801D980) fills the same field from the same
  numbers with the distance doubled, and `ScrollBackdrop` uses both results in the
  same way. 0x080E0824 is the only caller in the source.
- **Likely intended code:** `colors + backdrop->color_count - 160` with a
  halfword pointer, as in `LoadBackdrop`.
