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
