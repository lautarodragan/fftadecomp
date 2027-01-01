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
