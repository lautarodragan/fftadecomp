# Debug monitor toolchain profile (2026-12-30)

The development-cartridge debug monitor in `0x08FE0000`-`0x08FE3FFF`
(include/abi/upstream/shubshub/headers-abf21d825bd8/debug_monitor.h) is a
separately linked image: its first program runs at its ROM address plus
`0x01002000`, the second (from `0x08FE2000`) at plus `0x01001000`, and nothing
outside the image calls into it. It mixes ARM code, hand-written Thumb code
and compiled Thumb C (GDB's `condition_true`, `arm_get_next_pc`,
`thumb_get_next_pc`, the flash and fill commands). This note records which
compiler profile its C was built with, as was done for libgcc, m4a and
agb_flash (fork-plan.md 1b), and the evidence.

## Result

The monitor's C modules are built with **`agbcc -O2 -mthumb-interwork
-fprologue-bugfix`**. `-fprologue-bugfix` is the pinned pret/agbcc option that
"prevents unnecessary saving of the lr register" (toplev.c); pret added it
because some GBA games were built by an agbcc release without that defect.
It is recorded on `DebugMonitorEndStep_FE1FCC` (src/engine/08fe1fcc.c). The
eleven monitor modules selected before produce identical output with and
without it (each was compiled both ways and the assembly compared: no
difference), so they keep the flags they were verified with; a module added
to the monitor later takes the profile.

## Evidence

1. **The deciding shape.** `func_08FE1FCC` (44 bytes) is a leaf with one
   conditional branch that returns with a bare `bx lr` and saves nothing.
   In the pinned agbcc, `far_jump_used_p()` caches a positive answer in
   `current_function_has_far_jump`; it is first asked from
   `INITIAL_ELIMINATION_OFFSET` during reload, before branch lengths are
   known, so every leaf that contains a branch pushes lr. A synthetic leaf
   with an `if` shows it: `push {lr}` ... `pop {r0}; bx r0` with the default
   flags, a bare `bx lr` with `-fprologue-bugfix` (and with `old_agbcc`).
2. **The game never does this.** Of the selected `-O2` game functions that
   are leaves and contain a branch (820 by a scan of the ROM over the
   selected function ranges, no `bl` before the first `bx lr`), every one
   pushes lr; the three apparent exceptions of the scan are boundary
   artefacts (a function record that starts on the previous function's
   epilogue). So the profile is not the game's, and it is not a
   per-function knob: one observable decides it, and it separates the
   monitor from the game.
3. **`old_agbcc` is ruled out.** `old_agbcc` also omits the lr save, but it
   differs from agbcc elsewhere (`s_register_operand`,
   `use_return_register`, loop.c): with it three of the eleven exact monitor
   modules no longer match (0x08FE176C 27, 0x08FE18F0 17, 0x08FE1F04 23
   differing instructions). `agbcc -fprologue-bugfix` keeps all eleven exact
   and makes `func_08FE1FCC` exact.
4. **It is compiled C, not hand-written assembly.** `func_08FE1F04` contains
   an inlined copy of the same code (0x08FE1F9A-0x08FE1FB4): same registers,
   same order, the same three literal words. The two functions also compile
   as one unit with `func_08FE1FCC` as a non-static `inline` function: agbcc
   writes its out-of-line copy after `func_08FE1F04`, which is where it sits
   in the ROM, and the unit [0x08FE1F04, 0x08FE1FF8) is exact with the
   profile (6 instructions off without it). The selection keeps the two as
   separate modules, the upstream import unchanged.
5. **No version strings.** The image holds no compiler or library version
   text (an ASCII scan of 0x08FD0000-0x08FF0000 finds none), so the profile
   rests on code shapes only.

What it does not settle: whether the monitor was built by exactly the agbcc
release pret models with `-fprologue-bugfix`. The other monitor modules give
no further discriminating shape (none of them is a leaf with a branch).

## Effect on the remaining monitor code

`func_08FE1B04` (GDB's `arm_get_next_pc`, 964 bytes) is not a leaf; the
profile does not change its candidate (still one PC/instruction register
swap, 76 differing instructions at its run address). See
`tools/regalloc_explain.py` and undone/08FE1B04.c for that one.

## Reproducing

    python3 tools/quick_match.py --rom "$RETAIL_ROM" src/engine/08fe1fcc.c 0x08FE1FCC 44 \
        --sup asm/interfaces/08fe1f04.s --cflag=-fprologue-bugfix
    python3 tools/quick_match.py ... --compiler old_agbcc      # the old_agbcc check

`--compiler` and `--cflag` of tools/quick_match.py exist for checking a
recorded library profile; they are not for game code.
