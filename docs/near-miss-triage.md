# Near-miss triage (2026-12-29)

Snapshot of every known original code byte that the completed selection does
not yet build, taken at `e662655c` (published 93.49% C, 93.68% with original
assembly): **84,972 bytes in 60 ranges**. Ranges come from
`data/original-code-catalogue.json` (catalogue plus verified extensions) minus
the selected modules, the same computation as `tools/update_source_progress.py`.
Distances are instruction-level (difflib over the disassembly of the complete
original range and the candidate linked at the original address, pinned agbcc
`-O2 -mthumb-interwork`); "score" is the number of differing instructions.
They are diagnostics, not acceptance.

## By category

| Category | Ranges | Bytes | What it needs |
| --- | ---: | ---: | --- |
| Zero padding after a function that ends in `trailing_alignment_bytes` | 28 | 56 | Nothing; not source (the pad is `0000`, agbcc emits `C046`) |
| ARM-mode routines (`0x08005088`, `0x080050C8`) | 1 | 316 | ARM C or original assembly evidence; out of scope for Thumb agbcc |
| Candidate does not compile: headers lost with the December 7 publication (`0x08046A4C`, `0x08098E7C`, `0x0809B88C`, `0x080A23B8`, `0x080B8414`) | 5 | 30,722 | Rewrite; the retained C needs its context recreated first |
| No real candidate (`0x0808D624`, `0x080A5B98`, `0x080154D8`) | 3 | 11,944 | Fresh reconstruction |
| Candidate is mixed (instruction-bearing inline asm) or register-pinned C: `0x080B5A08`, `0x080AD66C`, `0x080AF230`, `0x080B351C`, `0x080EBB58`, `0x08082AEC`, `0x0806D664`, `0x081023E8`, `0x08134B88`, `0x0807A094`, `0x0807C28C`, `0x080A12FC`, `0x080B3150`, `0x0813B2A8` | 14 | 36,474 | Plain-C rewrite; `0x080EBB58` is exact plain C since lane 15 |
| Pure-C near miss, register allocation only: `0x08001244` (6 instr.), `0x0804DF08` (26) | 2 | 374 | See the per-entry notes |
| Pure-C near miss, structural (insertions, order, size): `0x080198D4`, `0x0801F2EC`, `0x080D241C` (1,036 B uncovered), `0x0807D240` | 4 | 3,354 | |
| Upstream `Parked/` sources and siblings (`0x080014C8`, `0x080016D4`, `0x080018A0`, `0x0806F994`) | 4 | 1,732 | Upstream sources that did not build or match as published |

Seven `undone/` entries (`0x080191B0`, `0x080194A8`, `0x080221E4`,
`0x08039424`, `0x0803AE80`, `0x08040B70`, `0x080A92E4`) were stale: their
ranges are already covered by selected modules. They were removed.

## Distance of the compiling candidates

| Entry | Bytes | Score at triage | Differences (register / stack slot / branch target / opcode / inserted) | State after the near-miss lane |
| --- | ---: | ---: | --- | --- |
| 0x08001244 | 120 | 6 | 6 / 0 / 0 / 0 / 0 | **exact** inside the object module [0x08000EC8, 0x080012BC) (`.LCn` numbering, patterns.md) |
| 0x0806F994 | 296 | 2 | 0 / 0 / 0 / 2 / 0 | **exact** (post-store re-read through a u8 local) |
| 0x080198D4 | 280 | 4 | 2 / 0 / 0 / 2 / 0 | 5: mask copy fixed (`(s16)glyph`), ORRS destination remains |
| 0x0804DF08 | 254 | 26 | 17 / 0 / 0 / 0 / 9 | **exact** (lane 36: combine-only zero uses keep index and following live, src/unknown/0804df08.c) |
| 0x080B3150 | 540 | 18 | 14 / 0 / 0 / 4 / 0 | **exact** pure C (inline clear helper, returned count; second lane) |
| 0x0801F2EC | 332 | 74 | 7 / 0 / 6 / 2 / 59 | **exact** (sibling's statement-per-partial byte assembly, macro helper) |
| 0x080A12FC | 770 | 314 | 19 / 7 / 10 / 6 / 262 | pure C from sibling 0x080A84E8; exact since 2026-12-30 (src/unknown/080a12fc.c: `s16` target coordinates give GCSE the 173-bucket table that orders the PRE spill slots) |
| 0x080D241C | 1,464 | 199 | 66 / 2 / 54 / 26 / 51 | unchanged |
| 0x0807D240 | 1,706 | 257 | 69 / 0 / 48 / 31 / 109 | **exact** (lane 37: choice-list build through two inline helpers, DRAW macro as a plain block; src/unknown/0807d240.c) |
| 0x0807A094 | 1,592 | 549 | 34 / 0 / 35 / 11 / 469 | plain C, 209 (sibling 0x080799C0's per-arm count and shared row cursor; register allocation only, 36 bytes short) |
| 0x08082AEC | 2,744 | 595 | 260 / 0 / 16 / 29 / 290 | mixed; unchanged |
| 0x080AD66C | 4,460 | 208 | 95 / 56 / 23 / 4 / 22 | mixed (13 instruction-bearing asm statements); 156 after minimize_pins (6 of 46 pins/barriers left) |
| 0x080AF230 | 3,392 | 201 | 75 / 32 / 42 / 9 / 40 | **exact** in plain C (lanes 56 and 59; src/engine/080af230.c) |
| 0x080B351C | 3,248 | 477 | 93 / 0 / 79 / 73 / 232 | pinned; 386 after minimize_pins (8 of 34 left) |
| 0x080EBB58 | 2,944 | 0 | — | exact with recovered bindings, but mixed (150 instruction-bearing asm statements) |
| 0x08134B88 | 1,616 | 30 | 25 / 4 / 0 / 0 / 0 | **exact** in plain C (lanes 60 and 63; src/battle/abilities/08134b88.c) |
| 0x081023E8 | 1,886 | 26 | 2 / 0 / 0 / 0 / 24 | 29 pinned locals; 426 instructions off without the pins |
| 0x0806D664 | 2,700 | 136 | 41 / 0 / 22 / 25 / 48 | mixed (21); 73 after minimize_pins (12 of 39 left) |
| 0x0807C28C | 1,372 | 318 | 55 / 0 / 13 / 38 / 212 | pinned; unchanged |
| 0x08098E7C | 494 | — | did not compile | **exact** (views recovered, inline search helpers) |
| 0x080154D8 | 720 | — | no candidate | **exact** (from sibling 0x08015110) |
| 0x080014C8 | 524 | — | no candidate | **exact** (types of sibling 0x08A39458) |
| 0x080016D4 | 460 | — | upstream parked, 424 B | **exact** (volatile OAM views) |
| 0x080018A0 | 796 | — | upstream parked, 740 B | 796 B, 95 instructions (register/slot only); undone candidate |

Candidates whose callees had only local names (`ResolvePanelTile`,
`CreateBackground`, ...) were linked with bindings recovered from the
original call targets and literal words at aligned positions (a diagnostic
script; every binding still needs the usual ABI review before selection).

## Reading the table

Most of the remaining bytes are not near misses. 30.7 KB have no compiling
candidate, 11.9 KB have no candidate at all and 36.5 KB have candidates that
lean on instruction-bearing inline asm or pinned registers (the large
same-size ones, `0x080AD66C` and `0x080AF230`, among them). Pure-C near
misses are only 3.7 KB, plus 1.7 KB of upstream parked sources and siblings.
So the per-byte rate of "fix the last few instructions" work is bounded by
that small pool; the next lane's volume is in plain-C rewrites of the mixed
candidates and in fresh reconstructions.

## Results of the near-miss lane

Six functions became exact pure C (2,826 bytes): 0x0806F994, 0x080016D4,
0x080154D8, 0x0801F2EC, 0x080014C8 and 0x08098E7C. Coverage 93.49% ->
93.69% (93.68% -> 93.88% with original assembly). Four of the six had no
compiling candidate at triage; three were written from a matched sibling
found by opcode-skeleton similarity, one from an upstream parked source.
New compiler observations are in patterns.md (post-store re-read through a
u8 local, HImode AND mask copy, macro vs inline helper, inline locals
sharing a stack slot, a shared QImode constant blocking loop-invariant
motion, `.LCn` numbering and GCSE PRE order as hash effects).

Remaining near-miss work, best value first: 0x080A12FC (slot order only),
0x080198D4 (one ORRS), 0x08001244 (exact inside one translation unit with
the five functions from 0x08000EC8), 0x080018A0, 0x0807D240.

## Tooling used

Reusable diagnostics in `tools/` (none of them edits the selection):

- `tools/quick_match.py --rom ROM SRC ADDR SIZE [--sup S.s] [--trailing 2]`:
  compile one candidate with the pinned profile, link it at its address with
  the external symbols, supplements and automatic `*_XXXXXXXX` bindings, and
  print EXACT or the instruction diff with a SCORE; saves `ab.json`.
- `tools/classify_asm_diff.py build/quick-match/ab.json`: counts register,
  stack-slot, branch-target, opcode and inserted differences.
- `tools/source_variants.py --rom ROM BASE.c ADDR SIZE VARIANTS.py`: scores a
  list of textual variants (`VARIANTS = [(name, [(old, new), ...])]`).
- `tools/find_opcode_siblings.py --rom ROM ADDR SIZE`: sibling finder.
- `tools/pool_diff.py WORK ADDR [--counts]` (after quick_match with
  `--work WORK`): constants, external callees, small field offsets and
  immediates that only one side has, independent of size and registers
  (lane 40; a wrong binding or field shows up here first).
- `tools/case_diff.py WORK ADDR [--show CASE] [--table N]` (after quick_match
  with `--work WORK`): a jump-table function split into the dispatch code and
  one block per case on each side, with a per-case difference count and a
  side-by-side view (lane 55; one case's size change no longer shifts the
  comparison of the others).

Details of what was used in this lane:

- `tools/find_opcode_siblings.py --rom ROM ADDR SIZE` ranks selected modules
  by opcode-skeleton similarity. Three of the six matches started from its
  top hit (0x080154D8 from 0x08015110, 0x0801F2EC from 0x0801F1A8,
  0x080014C8 from 0x08A39458).
- decomp-permuter-agbcc (pinned `1f7ef872b12f`, outside the checkout) with a
  bounded `timeout` per function and `--better-only --stop-on-zero`. The run
  directory holds the preprocessed `base.c`; `compile.sh` runs the pinned
  agbcc `-O2 -mthumb-interwork`, assembles, renames `__asm__` symbol
  bindings back with `objcopy --redefine-syms` (pycparser cannot parse
  them), re-inserts stripped `__attribute__((packed))` and links at the
  original address with the external symbols; `target.o` is the linked
  candidate with its `.text` replaced by the original bytes, so both sides
  have the same mapping symbols. Its hints were used for 0x0806F994 (89
  iterations), 0x08098E7C (a named difference local, an inline helper) and
  0x080A12FC (comparison operand order); every committed form was rewritten
  by hand.
- Binding recovery for candidates whose callees have only local names: link
  with placeholder addresses, align the instruction streams and read the
  original call targets and literal words at aligned positions.
- A `.LCn` sweep: prefix the candidate with a separate-section function that
  forces N constant labels (see patterns.md, "Constant-pool label
  numbering").

## Second lane (same day)

- `Object_08000EC8`: [0x08000EC8, 0x080012BC) compiled as one translation
  unit; 0x08001244 exact (+120 B). Imports stay credited per function
  (`upstream_functions`).
- 0x080B3150 rewritten in pure C from its pinned candidate (+540 B).
- Tried without a match (time-boxed): 0x080A12FC (GCSE slot order),
  0x080198D4, 0x080018A0 (permuter hints changed semantics), 0x0807D240,
  0x0804DF08, 0x0813B2A8 (106 instructions, register allocation),
  0x080D241C (`goto fail` to share the first failure block makes agbcc drop
  the whole switch: do not use), 0x080AF230 / 0x080AD66C / 0x0806D664 /
  0x081023E8 / 0x0807C28C with their pins stripped (291 to 426 instructions
  off; even the pinned versions are 136 to 318 off), 0x080EBB58 (stripping
  its pins makes agbcc fail on the remaining operand constraints), and the
  lost-header 0x0809B88C / 0x080A23B8 (about 1,900 and 3,600 instructions
  off). The rest of the mixed pool is multi-hour work per function.

## Uncatalogued gaps (same lane, 2026-12-30)

Ranges that no module and no catalogue row covers, found by walking
`src/completed-index.json` for gaps. Matching one adds its bytes to both the
published and the known-code totals, so the percentage moves much less than
the byte count (+978 bytes moved the C share from 93.741% to 93.745%).

| Range | Bytes | What it is | State |
| --- | ---: | --- | --- |
| 0x08FE1EC8 | 60 | debug monitor single-step driver | **exact** (src/debug-monitor/plant_next_step.c) |
| 0x08FE211C | 308 | debug monitor flash probe | **exact** (src/debug-monitor/detect_flash_cartridge.c) |
| 0x08FE2250 | 302 | flash erase, parameter blocks at the bottom | **exact** (src/debug-monitor/erase_flash_cartridge_bottom_boot.c) |
| 0x08FE2380 | 308 | flash erase, parameter blocks at the top | **exact** (src/debug-monitor/erase_flash_cartridge_top_boot.c) |
| 0x08FE24B4 | 352 | memory fill | **exact** (src/debug-monitor/fill_monitor_memory.c; integer work-area pointer) |
| 0x08FE176C | 164 | step-breakpoint planter | **exact** (src/debug-monitor/plant_step_breakpoint.c; integer work-area pointer, goto retry loop) |
| 0x0800CBFC, 0x0800CAF0, 0x0800C9E4 | 144, 268, 268 | affine scanline profiles | 0x0800CBFC **exact** (src/unknown/0800cbfc.c; one local for the divisor and the scaled quotient); 0x0800CAF0 **exact** (src/unknown/0800caf0.c; first iterator call through an inline helper, `offsets[top]` row cursor); 0x0800C9E4 10 instructions (undone/) |
| 0x0800E268 | 492 | shape-table span renderer | 119 instructions, full size (undone/) |
| 0x08FE1810 | 224 | condition test (GDB's `condition_true`) | **exact** (src/debug-monitor/is_condition_met.c, `link_address: 0x09FE3810`) |
| 0x08FE1B04 | 964 | ARM single step (GDB's `arm_get_next_pc`) | **exact** (src/debug-monitor/get_next_arm_address.c, `link_address: 0x09FE3B04`): exits that return `pc += 4` themselves give the PC the global-allocation priority it has in the original |
| 0x08FE1FCC | 44 | end of step (IME restore) | **exact** (src/debug-monitor/end_step.c) with the debug monitor's library profile `agbcc -O2 -mthumb-interwork -fprologue-bugfix`: a leaf with a branch that returns with `bx lr`, which the game's agbcc never emits (docs/debug-monitor-toolchain.md) |
| 0x08FE2000 | 284 | ARM code of the second monitor program | out of scope (ARM) |
| 0x0801BDBC | 2,908 | map collision step: floor lift + wall push (280-byte frame, nine calls) | 33 instructions at full size, all register/stack-slot/branch-target (undone/; lane 10: frame layout and shapes; lane 11: copies and reload order; left: GCSE bucket order of the late spill slots, one r8/r9 pair, one threaded branch) |

Modules now take an optional `link_address` (build_rom.py, compare_module_build.py,
prepare_module_selection.py, `tools/quick_match.py --link-address`): the
debug monitor's code is linked at its run address and still compared at its
ROM offset, which selected 0x08FE1810.

## Register-priority explainer and WIP tier (2026-12-30)

- `tools/regalloc_explain.py --rom ROM SRC ADDR SIZE [quick_match options]`
  (compiler: `python3 tools/agbcc_diag/build.py`) names the pseudos behind
  each register-level difference with their allocation inputs, rank and the
  competing pseudo (mismatch-diagnosis.md, "Register choices"). Checked on
  the old 0x08FE24B4 candidate (it names the work-base / fill-byte pair and
  the priority order that the integer-pointer fix reversed) and used on
  0x080198D4, 0x08FE1B04 and 0x0804DF08 (patterns.md rows). It explains;
  it has not yet produced a match by itself. Stack-slot orders (0x080A12FC)
  and structural differences (the affine trio's shared store) are outside
  what it reads.
- The WIP tier (undone/README.md, docs/wip-status.md, `tools/wip_status.py`):
  every candidate has a generated status block and an index entry with its
  blocker, what was tried and the options it needs to link; seven pin-free
  `.nopin.c` versions from the near-miss lane's scratch work were added as
  alternatives, and symbol-only bindings for nine candidates are in
  undone/bindings/ (unreviewed diagnostics).

## Allocation-input lane (2026-12-30)

Three candidates became exact pure C (1,546 bytes; 93.806% -> 93.907%,
the known-code total grew by 196 bytes that no catalogue row covered):

| Entry | Bytes | Was | What closed it (patterns.md) |
| --- | ---: | --- | --- |
| 0x0813B2A8 | 470 | exact only with 12% inline asm; plain C 106 off | caller-save rule: an index crossing 5 calls needs more than 20 loop-weighted refs to get r3; its reset in `do { } while (0)` adds one. The chunk argument written inside the call loads the function-pointer cell first |
| 0x080198D4 | 280 | 4 off | the measurement and `return` written in each arm (cross-jumped by jump2) instead of a shared `glyph` |
| 0x080018A0 | 796 | 95 off (frame 64 vs 60) | the height read once into its own local and one extent variable per axis (agbcc does not split live ranges) |

Tried without a match (recorded in undone/index.json): 0x0804DF08,
0x080D241C (CSE makes the copy `previous` canonical for `weight`),
0x0807A094 (split filtered-loop index: 209 -> 198), the affine scanline
store, 0x081023E8's `from` block, 0x080B5A08 with placeholder bindings
(3,157 instructions off: not a near miss).

## Lane 8 (2026-12-30)

Two candidates became exact pure C (1,106 bytes, both uncatalogued ranges;
93.907% -> 93.912%):

| Entry | Bytes | Was | What closed it (patterns.md) |
| --- | ---: | --- | --- |
| 0x0800CBFC | 142 (+2 pad) | 14 off | one local for the divisor and the scaled quotient (`w = r - l; w = Div(n, w) >> 8`): neither input is tied to it, so the arms store from different registers and are not cross-jumped ("Local allocation") |
| 0x08FE1B04 | 964 | 70 off (register swap) | exits that return `pc += 4; return pc;` themselves add references to `pc`, which then outranks the instruction word in global allocation; jump2 merges the copies back into one tail ("Global allocation priority") |

WIP progress: 0x0800CAF0 26 -> 9, 0x0800C9E4 47 -> 37, 0x0800E268 154 ->
119 at full size. Tried without a match (time-boxed, recorded in
undone/index.json where new): 0x0804DF08 (current-first loops with a local
keys pointer, an incremented single index: 26-50), 0x0807A094 (per-arm
`total` spellings: 740+).

## Lane 10 (2026-12-30)

0x0801BDBC (2,908 bytes, uncatalogued, no caller found) has its first
reconstruction in undone/0801BDBC.c: 1,692 -> 168 instructions off, full
size. The whole 128-byte local layout matches (inline helper frames as temp
slots, late ADDRESSOF structs: patterns.md, "Local frame layout") and the
shape diff is about 9 instructions; what is left is an r8/r9 swap in Fall's
cell loop, the spill slots of the late compiler pseudos (sp+244..272), the
`&ctx` reload for `ctx.to` and PushZ's `d` copy (patterns.md rows for the
single `n++` tail and the merged `height` variable). The step that mattered most for the
registers: one `height` variable for the loop and post-loop heights
(patterns.md, "Global allocation priority"). The greedy toggle runner used
(declaration order, widths, loop forms, statement order; accepting only
score and shape improvements) is in the lane's scratch, not in the tree.

## Lane 11: 0x0801BDBC (2026-12-30)

168 -> 33 instructions off (undone/0801BDBC.c, now `equivalent_not_matching`):
PushX/PushZ take the difference before the out pointer (CSE's copy swap needs
the argument and the parameter copy adjacent), the push sum through a `u16`
local (operand order), the zero stores ordered `xs; zs; xe; ze` (reload reuses
r0), `ctx.from`/`ctx.to` stored directly (the original's &ctx reload), and
Fall's centre through a `CellCenter3(Cell3 *, Vec3 *)` wrapper (pointer
parameters are copied after promoted scalar arguments). Rows in patterns.md.

What is left, each confirmed with a diagnostic agbcc (scratch only, never a
build input):

- 21 lines: the late spill slots sp+244..272 are GCSE pseudos numbered in
  hash-bucket order. The candidate has 1385 insns at GCSE (693 buckets); a
  forced table size of 677, 711, 747, 749, 789 or 791 gives the original
  order. So the original had a different insn count at GCSE (about 1352-1355
  or 1420-1423 with these pseudo numbers). Neutral parameter-type changes move
  the count by 2-9 each and do not reach it.
- 9 lines: n and the cbox pointer swap r8/r9; n's live length is doubled by
  update_equiv_regs' first-set-is-a-constant quirk. A pointer live length of
  250-350 or 24 weighted refs for n gives the original registers.
- 1 line: one branch the original threads straight to NewHeight's `-1`.

With the forced table size and the forced live length the candidate is 1
instruction off, so these three are the whole remaining difference.

## Lane 12: 0x0801BDBC exact (2026-12-30)

33 -> 0: src/map/terrain/slide_along_cells.c is byte-exact with the pinned agbcc (plain C,
2,908 bytes, uncatalogued range). The three residuals closed separately; each
was confirmed first with the diagnostic agbcc (forced table size / live
length) and then with the pinned compiler:

- r8/r9 (9 lines): the z overlap test inside three nested `do { } while (0)`.
  Flow weights references by loop depth, so `n++` counts at depth 6 and n has
  24 weighted refs (from 18), enough to outrank the cbox pointer despite its
  doubled live length. A first set that CSE cannot fold (`n = zero_var`)
  removes the doubling instead but overshoots: n then takes a low register.
- threaded branch (1 line): the new height computed in the open with an int
  temporary (`if (best == to->y) t = -1; else t = best; y = t;`). The block
  after the join then matches the `best != to->y` test insn by insn and
  thread_jumps (after CSE2) sends that exit straight to the -1 arm; an inline
  helper always leaves a `reg/v` parameter copy in the block, which blocks it.
- spill slots sp+244..272 (21 lines): GCSE's hash table size (insns / 2 | 1)
  must be 711 (or 677, ...). Type choices that combine erases later move the
  insn count without changing the code: s16 CellToWorld coordinates (+21),
  s16 instead of u8 for `blocked`, TestCell's `hit`, `any`, `mx`/`mz` and an
  s16 `moved` accumulator (+2..+6 each). A cuid-only product over nine such
  levers (HLOG compile, 0.2 s) listed 66 combinations at 1420-1427 insns; 60
  of them (1420-1423) are exact. The window also depends on pseudo numbers
  (the shifted loop bounds hash to 13800 + regno): 50-100 unused top-level
  locals made a 1359-insn variant exact at 679 buckets, which is the fallback
  when the count cannot be reached.

Tools (scratch, not in the tree): bin/ev.py (cuid, n/pointer stats and the
forced-size windows), bin/cuid.py (cuid-only product), bin/combo.py (pinned
score of listed combinations), bin/kscan.py (unused-local pseudo shift).

## Lane 13: diagnostic scans of the WIP tier (2026-12-30)

Two candidates became exact pure C (1,860 bytes; 93.926% -> 94.045%; 0x0807A094
has a catalogue row, 0x0800C9E4 extends the known-code total):

| Entry | Bytes | Was | What closed it (patterns.md) |
| --- | ---: | --- | --- |
| 0x0800C9E4 | 268 | 10 off | `double_radius = radius * 2` assigned right *after* the numerator that computes `radius * 2`: CSE reuses the numerator's register and leaves the copy to the long-lived pseudo in place, before the scale loop ("Expression shape"). Uncatalogued range |
| 0x0807A094 | 1,592 | 190 off (36 bytes short) | the save flags read inside five nested `do { } while (0)` (raises the CSE-derived save base above GCSE's hoisted table pointer, "Global allocation priority"); the filtered loop with its own row cursor and direct item reads ("Alias bases") and `skip = 1; skip &= r;` for its skip test ("Two-address destinations") |

Both scans now live in the tree: `tools/diag_scan.py` with the diagnostic
agbcc of `tools/agbcc_diag` (the pinned tree plus `env-switches.patch`:
GCSE_HSIZE/GCSE_HLOG, LA_REFS, LA_LEN, LA_DBL, LA_NODBL, CSE_SWAPLOG; with no
switch set its output equals the pinned compiler's). `gcse` forces every odd
GCSE table size within 40-60% of the natural one; `prio` doubles the live
length and doubles/halves the weighted refs of each pseudo in turn. Both are
for diagnosis only; every match above was measured with the pinned compiler.

Triage of every scored `undone/` candidate (scores in instructions off; the
gcse column is the best score over the forced sizes, the prio column the best
single-pseudo shift):

| Candidate | Base | gcse best (sizes) | prio best | Reading |
| --- | ---: | --- | --- | --- |
| 0x0800C9E4 | 10 | 10 (all 31) | - | not GCSE order; closed by statement order |
| 0x0800E268 | 119 | 119 (all 71) | 114 (several) | structural (row loop, count read) |
| 0x0804DF08 | 26 | 26 (all 30) | 25 | neither: the r1 conflict of the index (reload inheritance) |
| 0x0806D664 (pins) | 73 | 73 (all 323) | 67 (pseudo 733 refs halved) | pins dominate; plain-C rewrite still needed |
| 0x0806D664.nopin | 291 | 291 | 285 | no single rival |
| 0x0807A094 | 190 | 190 (all 187) | **19** (GCSE's table pseudo refs halved, or the save base's doubled) | priority: closed |
| 0x0807A094.asm | 542 | 542 | not run | superseded (removed) |
| 0x0807C28C (pins) / nopin | 318 / 366 | unchanged | nopin 358 | no single rival |
| 0x0807D240 | 251 | 251 (all 199) | 221 (pseudos 616/617) | partly priority, mostly the cross-jumped stores (26 bytes short) |
| 0x08082AEC (pins) / nopin | 595 / 749 | unchanged | nopin 627 (pseudos 937/938, temporaries) | |
| 0x080AD66C (pins) / nopin | 156 / 403 | 156 / 389 (one size, 533) | nopin **282** (compiler pseudo 2091 refs 4 -> 8) | a priority lever is worth trying on the plain-C route |
| 0x080AF230 (pins) | 170 | 170 at 4 sizes, 187 at the other 440 | not run (28 pins) | natural size already among the best |
| 0x080B351C (pins) / nopin | 386 / 674 | unchanged | nopin 584 (pseudos 718/719) | |
| 0x080D241C | 199 | 199 (all 207) | 168 (pseudo 118 refs 8 -> 4) | partly priority; the shared failure block is structural |
| 0x080EBB58 (asm) | 0 | 0 | - | exact only with asm; plain-C version still to write |
| 0x081023E8 (pins) | 26 | 26 (all 260) | 26 | pins dominate |
| 0x081023E8.nopin | 426 | 426 | **249** (user `high_mask`, refs 3 -> 6) | priority, but the nopin text is transliterated asm and needs a readable rewrite first |
| 0x08134B88 (pins) | 30 | **26** at 13 of 178 sizes (273, 279, 285, ...) | 30 | 4 lines are GCSE pseudo order; the rest is held by the pins |

Not scored (does not compile, no candidate or ARM): 0x08005088, 0x08046A4C,
0x0808D624, 0x0809B88C, 0x080A23B8, 0x080A5B98, 0x080B5A08, 0x080B8414.

Reading: the forced table size changes nothing for every plain-C candidate;
only 0x08134B88 (pinned) and 0x080AD66C.nopin react, by 4 and 14 lines. The
per-pseudo priority probe is the useful one: a single pseudo explained 171
of 0x0807A094's 190 lines, and the remainder were two local source shapes.
A probe result that names a compiler pseudo (GCSE's PRE/hoist registers,
numbered above the user variables) cannot be retyped; raise or lower its
rival instead.

## Lane 14: prio-scan leads (2026-12-30)

No new exact match; two WIP alternatives moved (both measured with the pinned
compiler; the probes with tools/diag_scan.py):

| Entry | Was | Now | What moved it |
| --- | ---: | ---: | --- |
| 0x081023E8.nopin | 426 | 142 | case 256 rewritten as readable plain C: field-by-field writes of DImode `Point` locals give the original's and/orr halfword merges, `from` written through a pointer keeps strh, a u8 `duration += 12`, the offset table copied as 12 + 4 bytes, and one `do { } while (0)` around the `last` stores (target outranks the spilled event parameter). Left: the order of GCSE's PRE copies before the bindings loop (frame 116 instead of 112); no single-pseudo or table-size lever on the rewrite |
| 0x080AD66C.nopin | 403 | 282 | lane 13's "compiler pseudo 2091" is the user variable draw_x of the second particle-walk expansion: two `do { } while (0)` levels around its read reproduce the probe at the full 4,460 bytes. prio on the result: best 276, so the rest is structural; the 4 READ_ACTOR_CELL asm statements are still there |

Probed without a change: 0x0807D240 (the 616/617 lead is a local-allocation
pair in one arm; what keeps the arms' tails apart in the original is the
reload registers of the offset constant and state's low copy, i.e. reload
round-robin order) and 0x080D241C (the original cross-jumps the mid-function
`return 0`s into the early `group == 0` copy; every `goto fail` spelling is
undone by jump optimization). Details in undone/index.json.

The diagnostic compiler's no-switch identity now holds for the whole
selection: `build_completed.py --build-dir` with `tools/agbcc_diag`'s binary
installed as `toolchain/agbcc` (old_agbcc unchanged) rebuilt all 5,586 modules
(5,582 compiled by it) with zero cache hits, `whole_image_identical`, and `cmp`
against the retail ROM passed.

## Lane 15: 0x080EBB58 in plain C (2026-12-30)

0x080EBB58 (GraphicsObjectCallback48RetailAsm, 2,942 bytes plus 2 of trailing
alignment, src/unknown/080ebb58.c) is exact in plain C: 94.045% ->
94.263%. The asm version (150 instruction-bearing asm statements, 39 pins, 45
barriers) was a register-level transliteration; the rewrite started from
scratch (850 instructions off on the first readable draft) and closed in
about ten steps, each measured with the pinned compiler:

| Step | Score | Change |
| --- | ---: | --- |
| first draft | 850 | the four scanline phases as one inline helper, natural C |
| table as a packed struct | 303 | `struct __attribute__((packed)) { u16 count; u16 attribute[160]; }` read through one pointer: the original's `adds r0, r4, r0; ldrb [r0, #2]` indexing and the table pointer in sl |
| display bits in two steps | 281 | `control = display \| 0x2000; display = control \| 0x8000` (and `& 0xDFFF`, `& 0x7FFF` in phase 262) |
| field loads first | 103 | `phase = w->phase; vertical = w->vertical;` before the shifts, `renderer = w->renderer` before the windows and table pointers |
| ramp read | 11 | `Ramp.value` volatile, read into a u16 and sign-extended: ldrh + lsls/asrs instead of ldrsh; this also removed a duplicated exit test of the row loop |
| camera pointer, AND split | exact | `u16 *cameraY = &camera[1]` as in the asm version; phase 262's two ANDs |

Things that did not work, for the record: writing the helper as a macro (GCSE's
PRE hoists `&upper`/`&lower` into sl/r9 for the whole switch); declaring the
ramps inside the inline helper or the case locals inside their case blocks
(new frame slots per expansion, frame 144 or 172); reading `upper->value` in
each arm (the pointer parameters get spill slots). The rules are in
patterns.md (Expression shape, Local frame layout).

Also removed: `d7/wp` and `e8/wr*`, quick_match work directories that lane 14
committed by mistake (they held build products and the original bytes of
those ranges). Give `--work` an absolute path outside the checkout.

Follow-ups probed in the same lane (no new match):

- 0x081023E8.nopin (142): the PRE copy order before the bindings loop is a
  matter of GCSE expression indices. GCSE inserts the PRE copies in index
  order (first appearance as a SET source in the insn stream) and numbers
  the new pseudos in hash-bucket order; the candidate's `first.z`
  read-modify-write creates the &first address copy before the Motion
  arguments. Building `first` in an inline helper that takes `&work->main`
  and `work->bufferA` as parameters, plus `buffer_b = work->bufferB;` read
  before `p = &from`, gives the original order (main, bufferA, &first,
  bufferB, &from, &last) and removes the `&main + 140` derivation, but the
  score is 144-146: &first still takes r8 and bufferA is spilled (frame
  116). diag_scan prio on that version: best 139. Recorded in
  undone/index.json, not kept.
- 0x080AD66C.nopin (282): the four READ_ACTOR_CELL asm reads and the ldrsb
  asm are not needed (plain `motion->actor->x` and `motion->trail_dx` give
  identical output); two one-instruction asm statements remain
  (`trail_array = flags + 4`, which CSE folds to motion + 68 in every C
  spelling tried, and the clamp copy before `horizontal->position = ...`).

## Lane 17: 0x081023E8 in plain C (2026-12-30)

0x081023E8 (RemainingBand43_001023E8, 1,886 bytes plus 2 of trailing
alignment, src/unknown/081023e8.c) is exact in plain C: 94.263% -> 94.403%.
Lane 16 left the plain-C alternative at 91 off with &first in r8 instead of
r6 and bufferA spilled (frame 116 vs 112). Steps, each measured with the
pinned compiler:

| Step | Score | Change |
| --- | ---: | --- |
| lane 16 | 91 | |
| do-while around `last.z` only | 42 | the r6 conflict was a local-alloc quantity: the 0xFFFF merge mask (set in the first point's merge, reused by CSE for `last.y`, live across the first Motion call). The do-while lever around all three `last` stores counted its use at depth 2, so it outranked the block's other call-crossing quantities and took r6 before global allocation; &first then conflicted with r6 and got r8. With the mask's use outside the loop it takes r9 locally, global-alloc evicts it for bufferA (r8), &first gets r6 and the mask is spilled to the first slot (sp+84), as in the original |
| `buffer_b` read before `p = &from` | 36 | GCSE copy order bufferB, &from |
| no do-while at all | 145 | a loop before the second Motion call stops PRE from replacing its `&work->main`/`&last` arguments with the hoisted copies; without it the copies are used (but reload differs) |
| `source->x + offset`, `source->z + offset` for `from` | 5 | the original loads the offset first; with this operand order the reload choices of the whole block follow |
| `buffer_c`/`buffer_d` declared after `u8 orientation = ...` | exact | orientation's index temporary and buffer_c are both evicted by reload and get stack slots in pseudo order; declaring the buffers after the orientation read numbers them later (sp+104/108 as in the original) |

Then phases 0 and 257-264 were rewritten readably (formatting, u8-returning
predicates instead of `(u8)` casts, `u8 i` loops, a literal 0 instead of the
null motion); all identical.

Diagnosis used new agbcc_diag switches (tools/agbcc_diag/env-switches.patch):
`GR_WATCH=<regno>` prints the insn that adds each hard-register conflict of
one pseudo during global_conflicts (the `.greg` conflicts lines are
post-allocation), `GR_LOG=1` logs every global find_reg decision and the
local-register eviction test, `LA_GLOBAL=<regno>` keeps a pseudo out of
local-alloc (91 -> 48 here with the mask forced global, which confirmed the
reading). Combined with `AGBCC_QTY_DUMP` (phys of each local quantity) this
locates "why is register X not free" in one run.

## Lane 18 (2026-12-30)

One uncatalogued function became exact plain C; two WIP candidates were read
with the new diagnostic switches (no new match among them).

| Entry | Bytes | What |
| --- | ---: | --- |
| 0x08A398B0 | 6 (+2 alignment) | **exact** (src/unknown/08a398b0.c): `context->control63 = value`, between 0x08A398A8 and 0x08A398B8 in the block copied to IWRAM; table slot 0x08394050 points at its installed address 0x03006CFC. No catalogue row covered it. A gap walk over every catalogue, selection, snapshot and `undone/` range finds no other non-fill bytes below the first resource (0x0814942C); the only other gaps are the debug monitor's ARM program (0x08FE2000) and the resource area |
| 0x080D241C | 199 -> 182 | the goto layout replaced by a natural `for (;; row++)` loop with the dispatch code inside it: expand_end_loop rotates the leading draw and its `break` to the bottom, which is the original's layout (190); `int weight` and `u16 previous` then 182. The return merge is read in the `.greg` RTL (patterns.md, "CFG, returns and loops"): every mid `return 0` is its own block before jump2, and jump2 tries the fall-through `return 0` before the epilogue first, so all copies merge there |
| 0x0807D240 | 251 -> 249 | LA_GLOBAL on the prio probe's pseudo 617 (the constant 4 of `data_0200F235 = 4`) alone gives the probe's 221, so that lead is a local-allocation choice. The pressed == 16 arm's index wrap is `if (index >= count - 1) index = 0; else index++;` in the original (249). The tails of the two arms stay cross-jumped here; in the original their `*state` stores use different reload registers |
| 0x0804DF08 | 26 (unchanged) | GR_WATCH on `index`: its only hard-register conflict is r0, from the local quantity `index << 2`; the original's register shift is what a *pseudo* copy of blend born at the loop top would give (it would take r1). Every source spelling of such a copy is merged by CSE or lives across the loop (undone/index.json) |

Also in this lane:

- No-switch identity of the current diagnostic compiler (build/toolchain/agbcc_diag
  with GR_LOG/GR_WATCH/LA_GLOBAL, sha256 7e583214...): installed as
  `toolchain/agbcc` in a `--build-dir` (old_agbcc unchanged),
  `build_completed.py --jobs 2` compiled all 5,588 modules of 765a6e1b
  (5,584 with it) with zero cache hits, `whole_image_identical`, and `cmp`
  against the retail ROM passed.
- The eight `*Body` rows of data/functions.csv (and data/functions.json) at
  0x08A39920-0x08A41B10, which lie wholly inside
  original-code-catalogue.json's `excluded_non_code_ranges` (0xFF fill, lane
  17), now have `recorded_state` `excluded_non_code` instead of `unassessed`,
  so the contributor page no longer offers them as work. The rows stay for
  their identities.

## Lane 19: 0x080AD66C in plain C (2026-12-30)

0x080AD66C (CoreRegion_000AD66C, 4,460 bytes) has a readable plain-C
candidate, undone/080AD66C.plain.c, at 14 instructions off with the full
size (the asm versions: 156 pinned, 282 without pins). Written from scratch
from the types and the case structure, each step measured with the pinned
compiler:

| Step | Score | Change |
| --- | ---: | --- |
| first draft | 950 | natural C: inline StepAxis/UpdateParticles helpers, macros for the effect spawn and tile arithmetic (4,376 bytes) |
| address-taken locals in their blocks | 921 | scalar locals get frame slots at their first `&`; the boxes are BLKmode and allocated at the declaration, so they belong in the subphase == 2 block (frame 144) |
| trail fields from the first trail's field | 811 | `WordAt(index * 88, &motion->trails[0].axis.velocity)` (scalar argument first) for the selected trail's words |
| projection operand order, particle loop shape | 585 | `target - (position >> 8) * dx`; the occupied scan written out with its flag (the original stores and retests it) |
| walking trail pointer | 370 | `for (i = 0, trail = ...; i < 2; i++, trail++)` with the descriptor read through `trails[i]`: biv elimination, `flags + 4` base |
| StepTrail on the trail itself, lane 14's draw_x lever in both loops | 382 | accesses off the trail register, not trail + 4 (the score counts the 8 missing bytes' shifted targets; a section-aligned diff said 199) |
| statement macros without do-while | 130 | patterns.md (CSE equivalence paths): loop notes end CSE1's block |
| no `trails` variable, collision reads in order | 60 | the base becomes a loop register in the original's spill slot |
| `alpha = fade; alpha = -alpha` | 56 | |
| x and y reassigned for Draw | 29 | the original holds the screen and the draw coordinate in one register (r6/r2): one variable each, read again before the call; the do-while lever is no longer needed |
| `distance = dx + dy; distance = (distance << 8) >> 1;` | 19 | the sum stays in dx's register |
| case 1 separation in two statements, `separation <<= 8` | 14 | |

Left (14): the trail loop's preheader order (the original: &effect_x,
offset 0, trail, the descriptor giv, &effect_height) and the trail pointer
increment placed before the descriptor giv's, plus an r0/r1 swap in the
`trail_dx = dx` byte copy. The asm statements of the nopin version
(`trail_array = flags + 4`, the clamp copy) and the draw_x do-while lever
are not needed by the plain version.

## Lane 20: 0x080AD66C to 3, do-while sweep, WIP count (2026-12-30)

0x080AD66C's plain version (undone/080AD66C.plain.c) is at 3 instructions
off with the full 4,460 bytes (`equivalent_not_matching`: one r0/r1 swap).

| Step | Score | Change |
| --- | ---: | --- |
| lane 19 | 14 | |
| loop body at 208 real insns (`*&` RMW stores, indexed switch arms) | 7 | pass-1 strength reduction: preheader `&effect_x`, offset, (trail), descriptor, `&effect_height` as in the original |
| no `trail` pointer variable: every access `motion->trails[i]`, `StepAxis(&motion->trails[i].axis)` | 3 | the call argument `&trails[i]` becomes the reduced walking register; init and increment in the original's order |
| the `*&` stores and the store helper dropped again | 3 | the indexed loop alone is small enough |

Why: the `.loop` dumps show both passes. The original's interleaved
preheader is pass-1 hoists, then pass-1 reduced-giv inits, then a pass-2
hoist. Pass-1 reduction of `i * 88` needs the constant 88 hoisted first,
and that movable (savings 4, lifetime 4, threshold 13) moves only when the
loop has at most 208 real insns; the pointer version had 212. Each step
was confirmed in the dump (`moved to` for insn 206 in pass 1).

Left (3): `motion->trail_dx = motion->dx` loads the byte into r1 and puts
the address in r0; the original has them the other way round. That is
local allocation. The address pseudo (r22 + 308, BASE_REGS preferred)
outranks the byte (2 refs over 2 luids against 2 over 4). The dz copy's
address (r22 + 309) prefers STACK_REG and is left to global allocation,
which gives the original's order. LA_GLOBAL on the dx address, or LA_REFS
doubling the byte's refs, reproduces the original. Source shapes tried are
in undone/index.json.

do-while statement macros in the other candidates: 0x08082AEC's
`fill_selection16` as a plain block, 595 -> 577 (nopin 749 -> 731), kept;
its `COPY_ORDERED` is worse unwrapped (605 / 760). 0x0807D240's
`DRAW_CHOICE_ROWS` gives 249 -> 243 but 4 bytes shorter, not kept.
0x080A23B8 (compiles again since lane 21; 3,628 off, 216 bytes short)
has four do-while macros. Unwrapping MarkClassification or
MarkAmountClassification scores 3,611 / 3,615, but the candidate is then
236 / 228 bytes short. UpdateCounterParts is unchanged. IncrementSaturatingByte
is used before an `else` and does not compile unwrapped. None is kept: at that
distance the scores are noise, and the file is lane 21's. 0x080B5A08 does
not link, so it was not measured.

`tools/wip_status.py` now counts WIP bytes only inside the known-code
denominator. 920 bytes of WIP ranges are outside it: all of 0x0800E268 and
the tail of 0x080D241C past 0x080D2828. The catalogue itself is unchanged.
Adding those ranges would change the official denominator, and
`verified_code_extensions` is regenerated from the `snapshot_nonexact`
entries by tools/integrate_reconstruction_snapshot.py.
(Lane 23: both ranges are in the denominator now; see below.)

## Lane 23: 0x080AD66C exact in plain C (2026-12-30)

The last 3 off (the r0/r1 swap in `motion->trail_dx = motion->dx`) is a
local-allocation priority: the byte (2 refs over 4 insns, 5000) ranked
below its store address (2 over 2, 10000). Reading dx into an s8 local two
`do { } while (0)` levels deep counts the load at depth 3 (4 refs, 20000),
so the byte takes r0 first. The same lever on the dz read is needed: the
depth weight also lands on the &dx base (a global pseudo), and with dx
alone &dx and &dz trade r2/r3 (18 off). With both: exact, 4,460 bytes, now
src/unknown/080ad66c.c. One level (7500) is not enough; the statement
wrapped whole doubles the address too.

## Lane 22: 0x0809B88C 1320 -> 951 (2026-12-30)

No new exact function. 0x0809B88C (undone/, plain C) moved from 1,320 to 951
instructions off and from 162 to 50 bytes short, in five measured steps
(patterns.md, "CFG, returns and loops", lane 22 rows):

| Step | Score | Bytes short | Change |
| --- | ---: | ---: | --- |
| lane 21 | 1320 | 162 | |
| animation clamp as `switch` (0,1 / 2,3) | 1317 | 150 | the original's signed range tests |
| state read as `record->state` | 1151 | 54 | loop.c hoists record+220 before the loop (the original's entry); most pop tails stop cross-jumping |
| route position as an inline helper taking &x/&y | 1149 | 38 | x/y addressable at sp+8/sp+12, &y hoisted to sp+28 |
| state 20's counter as volatile `gDisplayRegisters[76]++` | 1145 | 30 | |
| `goto finish` into the early-return block | 1002 | 30 | the shared finish copy between the early return and the loop |
| block-scoped segment temporaries in states 2/3 | 976 | 22 | they take r8/r9 in local-alloc; the state pointer gets sl and r6 joins the reload rotation |
| coordinate words as an 8-byte pair struct | 951 | 50 | `[pair, #4]`; state 3 at its original size |

What is left: the original reads the continuation depth through the state
pointer (`[sl, #2]`) and stores the just-pushed state as a constant, which a
pointer variable (`s[1]++`) reproduces, but with a pointer variable the
candidate is at 1110: only r0-r5 are ever spilled there, so the reload
rotation and with it the cross-jumping of command 6 into command 4 of the
0x0809B470 dispatch differ. The field form gets r6 into the rotation and sl
for the state but cannot give the `[sl, #2]` accesses. 0x080A23B8 was not
started in this lane (see undone/index.json for its frame notes).

## Lane 23: known-code denominator (2026-12-30)

Tech lead's decision: real code belongs in the denominator. 0x0800E268 (492 B; Thumb prologue/epilogue, literal pool up to
func_0800E454, bl callers 0x0800F956 and 0x0800F962) and the tail of
0x080D241C past 0x080D2828 (428 B; 0x080D2820 is code, not the literal
pool data/functions.csv names, and the function ends at its epilogue at
0x080D29D0; bl callers 0x080488E8 and 0x08122328) carry a `known_code`
evidence field in undone/index.json. `verified_code_extensions` is now
generated from those entries and the `snapshot_nonexact` ones by
`tools/integrate_reconstruction_snapshot.py extensions` (the metadata step
calls the same function); tests/test_known_code_extensions.py checks the
catalogue against it. The old generated entry (0x0813B2A8, closed since)
dropped out; it is inside a catalogue row anyway. Denominator 1,351,398 ->
1,352,318, official 94.733% -> 94.668%. 0x080D29D4-0x080D2BF4 (544 B, no
catalogue row) is two exact Thumb modules (OriginalGameplayDependency_000D29D4
and _000D2AD0), already counted through their spans. Still outside: the
debug monitor's ARM program at 0x08FE2000 (284 B), which has no undone entry.

## Lane 25: function catalogue rows for known code (2026-12-30)

data/functions.csv and data/functions.json (the contributor page's copy)
now agree with the known-code evidence: the two rows
`US-000D241C-000404 SelectWeightedMissionReward` (1,028 B) and
`US-000D2820-000008 CompilerLiteralPool` (8 B, which is code inside the
function) are replaced by one Thumb row `US-000D241C-0005B8` (1,464 B, to
0x080D29D4), and 0x0800E268 gets the row `US-0000E268-0001EC func_0800E268`
(492 B). No tool writes these files; the identity is
`US-<offset>-<size>`, so a corrected span is a new identity. Both rows stay
`unassessed` until their code is exact. tests/test_function_catalogue.py
checks identities against spans, that rows are sorted and disjoint, that the
JSON mirrors the CSV's spans, and that every undone/ candidate with a
`known_code` field has a row of exactly its span. The catalogue is the
historical manifest: published modules outside it (about 950, e.g.
src/unknown/0800e1a0.c) still have no row; the denominator does not read it.

### Lane 25: near misses (2026-12-30)

| Candidate | Before | After | What changed |
| --- | --- | --- | --- |
| 0x080D241C | 182 | 83 | the row draw and unit build as a static inline helper returned by the entry function (the `return 0`s now cross-jump into the early copy, as in the ROM), u8 weight |
| 0x0800E268 | 119 | 113 | volatile `count` read into a u16 local in the loop condition (ldrh + lsls/asrs), the row loop's variables in their own block (the ROM's frame and spill) |
| 0x08134B88 | 30 | 30 | minimize_pins removes none of its 150 sites; a mechanical plain-C version is 373 off |

0x080D241C's remaining difference is one register: CSE ties `previous`
to `weight` at the copy `previous = weight`, so the ROM's caller-saved
previous (r2, stored at sp+52, frame 56) does not appear. 0x0800E268's
loop layout (entry `count > 0`, `b.n` into the bottom checks) appears when
the whole loop is a static inline helper, but that version has one live
value fewer (472 bytes); in the function body the entry copy of the
checks gets other temporaries and is not cross-jumped. 0x08134B88 needs a
structural plain-C rewrite before the GCSE levers can be tried pin-free.

## Lane 24: 0x080A23B8 exact in plain C (2026-12-30)

The 5,056-byte action resolver (BattleCoreFlow_000A23B8, now
src/unknown/080a23b8.c) was a volatile-accessor transliteration 3,628
instructions off and 216 bytes short. A rewrite from the disassembly with
record, target-row and unit structs went 1,040 -> 741 -> 292 -> 54 -> exact:

| Step | Score | Change |
| --- | --- | --- |
| first structured draft | 1,040 | rows as `rec->rows[i].field`, function-pointer clear/copy, switch on the record kind |
| arm order, switches, OR of a comparison | 741 | drain/damage test inverted (damage arm first), nested switch on the tag, `result \|= (status & 0x200) != 0` |
| classification in inline helpers | 292 | the inlined `&rec->rows[i]` argument forms the ROM's `(rec + i*44) + 32` row base |
| switch written in each helper, case 3 total reused for the HP | 54 | allocation of the effect pass (found with agbcc_diag `LA_REFS`) |
| inline unit setter, u32 byte deltas, `SignedAmount()` | exact | load order of two global stores, operand order of the displacement sums, one sign-extended amount for two tests |

The new rules are in patterns.md (Expression shape, CFG, Address
definitions, Global allocation priority).

## Lane 26: 0x080D241C exact in plain C (2026-12-30)

0x080D241C (SelectWeightedMissionReward, 1,462 bytes plus 2 of trailing
alignment, src/unknown/080d241c.c) is exact in plain C. Steps from lane
25's 83, each measured with the pinned compiler:

| Step | Score | Change |
| --- | ---: | --- |
| lane 25 (inline row-draw helper, u8 weight) | 83 | |
| `do { previous = weight; } while (0)` | 90 | previous and weight apart (56-byte frame), but previous (6 refs, 1333) outranks the bonus (588), which is spilled |
| `do { do { remaining -= previous; previous = weight; } while (0); } while (0)` | 58 | previous has 9 weighted refs over 2 calls: CALLER_SAVE_PROFITABLE (4 * 2 < 9), so once r4-r7 are taken it gets r2 with the save at sp+52 before the high registers are tried; the delta and the bonus get r8 and sl |
| one function-level `j` for the five party job scans, `k` for the template scan | exact | update_equiv_regs doubles a counter's live length at its first `= 0` only; the shared counter (55 refs over 150) outranks the scans' pointer givs (11 over 24), so the counter takes r1 and the giv r2 as in the ROM |

The diagnosis: LA_REFS=45:9 with LA_LEN=45:1000 on previous reproduced the
58 form, and LA_LEN/LA_REFS on the first scan's counter (82) the
counter/giv order. The 2 bytes after the epilogue are alignment (0000 in
the ROM), so the module is 1,462 bytes with `trailing_alignment_bytes` 2.

0x0800E268 (113, unchanged): the `.lreg` dump shows the entry copy of the
row checks with a fresh pseudo for `(s16)row` (395) and the bottom copy
with the original one (156); both are global, and the copies merge only
if both get the same register. 156 is allocated first and skips r0-r2 in
find_reg's pass 0 (`regs_someone_prefers`), so it takes r3 and 395 r1; the
ROM has r1 in both. Tail variants (duration reads) are 111-115 (index.json).

## Lane 27: 0x0809B88C exact in plain C (2026-12-30)

0x0809B88C (AdvanceBattleSceneRecordProgression, 3,626 bytes plus 2 of
trailing alignment, src/unknown/0809b88c.c) is exact in plain C. The range
already lay inside the known-code denominator (the catalogue rows
PushRecordState .. DirectionForDelta after it are its inlined helpers).
Steps from lane 22's 951, scores as tools/quick_match.py counts them (the
normalized hunk count of scratchpad hunks.py in brackets, which ignores
shifted branch targets):

| Step | Score | Change |
| --- | ---: | --- |
| lane 22 | 951 [852] | |
| pushes through inline helpers taking &state, new state stored by `SetStateAt(next, PushStateAt(...))` | 1386 [681] | `[sl,#2]` depth reads, the pushed state reused as a constant |
| `38 != 3` pushes in the then-arm of cases 4-7 | 1249 [496] | cases 4/5 cross-jump into 6 and 7 as in the ROM |
| node read in each expression (states 0, 12, 13, 18), state 9 `if (w > 0) w -= 1` | 1177 [479] | |
| state 1's clear call reads the global back (no `workspace` local) | 564 [412] | |
| saved position in x, limit test before the index read | 543 [388] | |
| walk loop with goto exits, interpolation call in do-while(0), doubles | 432 [275] | the loop head stays on top; r6 local beats the state pointer in global.c's kick test |
| state 3 sets state 4 (no push of 3), node stores through a union | 406 [250] | the ROM re-reads the node pointer after each halfword store |
| state 1's allocation cast, block-local workspace reads and step deltas, remainder from the quotient, `w && --w`, saved_height declared before accumulated | 295 [168] | the cast forms the global's address before the call; spill slots follow declaration order |
| limit swap through a block-local base and result, state 6/7 `+=` with the index in the store | 222 [129] | |
| `/` for the sign and the height index (__divsi3), __fixdfsi conversions | 136 [52] | the libcall loads the divisor first; this fixed the reload rotation from state 22 on |
| per-expression node reads in states 3/25/26, step deltas, table as array member | 117 [33] | |
| state 2 `break` after the route check, block-local base for the speed block | exact | the jump straight to the shared return keeps reload inheritance of r6 |

agbcc_diag GR_LOG (`KICK?` lines) found the state-pointer/r6 conflict; LA_REFS
and LA_LEN on the locals or the state pointer reproduced the fix before the
plain-C lever was found.

## Lane 28: 0x080B8414 fresh reconstruction, no candidate -> 4 (2026-12-30)

The retained file was only a stack-metadata wrapper around a body that
existed nowhere. The range is one 8,790-byte function (frame 0x9C): the
per-frame update of the roster unit selection menu that 0x080B8100 creates
(src/battle/080b8100.c), called from state 14 of src/engine/08092784.c with
the pressed and repeated buttons. A prologue moves and draws the seven
panels, then a switch on the menu's state stack (37 entries, case 31 is the
default) runs the state; the case blocks follow jump-table order except 16
and 17, which sit between 12 and 13. The draft was written straight from the
disassembly (about two hours) and compiled at the first attempt. Scores as
tools/quick_match.py counts them (scratchpad casediff totals in brackets):

| Step | Score | Change |
| --- | ---: | --- |
| first draft | 2053 [1560] | 8,836 bytes, macros for the stack, the panel slides and the cursor focus |
| stack operations as inlines on `&menu->stack`, clear as an inline | 1681 [1178] | one base pseudo: CSE folds the depth after a clear |
| cursor stores through `gTitleResult.cursor` | 1650 [1098] | the ROM forms 0x0200F390 from 0x0200F3AC for them |
| 2/0 side selector as a nested if | 1421 [933] | `movs r1,#2` before the flag test |
| cursor reads through `&cursor.position`, placement test as an inline taking points/count/x/y by value | 846 [561] | |
| free-point search as an inline with output pointers, marker loop as an inline | 728 [514] | |
| `void *` parameter copied into the menu pointer | 728 | prologue exact |
| case 4 search as while + inner wrap, case 12 flag reads from memory, `(x << 5) + 16` | 665 [341] | |
| case 20's `flags \|= 3` in both arms after the camera call | 346 [154] | jump2 cross-jumps the call; all later cases exact |
| no `**focus` variable in cases 13/15, case 13's MapPosition at its block top | 27 | every spill slot matches |
| case 20: block-scoped object pointers, the selected point in a local `{s16 x, z, y}` | 4 | |

Left (3 instructions and one trailing alignment halfword): case 4's
`menu->index = 0` before its search loop. The original forms the address
with both registers from the reload rotation (`ldr r0,=0x25F; adds r1,r6,r0`),
which suggests the address pseudo had no hard register there (an equivalent
address substituted by reload); the candidate's local-alloc gives it r0 and
the constant takes r1. AGBCC_QTY_DUMP shows no quantity overlapping it, so
neither priority nor declaration order moves it. Tried without change: for/
while/for(;;) spellings of the loop, an inline helper (worse: 351/393),
the coordinate temporaries' types and order.

## Lane 30 (2026-12-31)

0x080B8414 stays at 4 (the 3 instructions of case 4's index reset and the
trailing halfword). The qty dump puts the address pseudo of
`menu->index = 0` (800) alone in its life (block 75, birth 38, death 40;
LA_GLOBAL shows conflicts {r3, sp} only), so local-alloc and global-alloc
both give it r0; the original's r1 needs a quantity holding r0 across that
insn or a register suggestion. The expander does create a constant pseudo
(799 = 607) that combine folds. A scratch build of the diagnostic compiler
that refuses that single combination (`COMB_NO=<insn uid>` in
try_combine; not in the tree) ties 799 to 800 and gives
`ldr r0; adds r0, r6, r0`, so "the constant stayed in its own pseudo" is
not enough by itself: the constant would also have to live past the add,
or 800 would have to be a register that already has a quantity (set
twice, or not local). Every address and value spelling tried leaves the
RTL unchanged (undone/index.json); the prio switches on every pseudo of the
block give nothing below 4.

0x0800E268 went from 113 to 89 (plain C, still in undone/): the frame count
is the halfword at +0x294 (the original forms the offset as `movs #165;
lsls #2`; the old layout read +0x296 from the pool), and every placed-frame
read goes through one function-scope pointer assigned at each use. That
pointer is set three times, so it is a global pseudo that local-alloc
cannot tie to the dying offset; reload copies sl into r2 and the pointer
lands in r3 (`mov r2, sl; adds r3, r2, r0`), as in the original, in the head
and both tail reads. The head is now exact up to the coordinate sums. Left:
the narrowing of x is split around y's sum in the original (`lsls r1` right
after x's add, `asrs r1; mov r8, r1` after y's), left in r8, ranges in r7,
the row in r3, and the original's loop entry (`count > 0`, `b.n` into the
checks; 508 bytes against 492).

## Lane 31 (2026-12-31)

0x080B8414 stays at 4. The original's `ldr r0,=0x25F; adds r1,r6,r0` needs
r0 free at the address insn of `menu->index = 0`. A block pointer used for
the store and the loop (371), an s32 mirror of the index (473) and the
loop as `if` + `do while` (460) are all worse. Nothing new is live in r0
in the original there either: r0 holds `flags | 3` until the flags store,
then the count load.

0x08046A4C, per-state diff (casediff, default counted once) 2346 -> 2103,
SCORE 2996 -> 3220. SCORE follows the jump-table words, which move with
the body size, so judge this function by the per-state diff. The whole-function
hunk count is also unreliable once blocks move, because difflib pairs
unrelated 90-instruction runs.

- set_state as a field access (`((struct ProgressionSlotArea *)ctx)->
  slots[slot].state`). The original's store tail is `ldr r0,[r0]; movs
  r1,#204; muls r1,rS; adds r0,r0,r1; [value load]; ldr rC,=0x987; adds
  r0,r0,rC; strb`: context first in the sum, and the 0x987 part added after
  the stored value is read. Only the field path (get_inner_reference, bit
  position legitimized by emit_move_insn) produces that. Every flat
  spelling expands as (204*slot) + context. The learned rows at +0x694 are
  36-byte structures for the same reason.
- State 58 with both arms written out (the original keeps two store tails),
  state 29's row reset on a block s32 (the original reverses that loop),
  and states 9 and 29 with signed counters (the original's blt/bge/ble).
- The main remaining cause is the reload rotation's spill set. finish_spills
  builds one `spill_regs` list for the whole function from every register
  any insn needed for a reload. The original's list is {r0-r5, r7}: r7
  serves 16 of its slot-parameter reloads, the candidate's never. A scratch
  agbcc (scratchpad L31/cc/work, `SPILL_ADD=7` and `SPILL_LOG=1` in
  finish_spills/find_reload_regs; diagnosis only, not in the tree) takes the
  current candidate from 2103 to 1979 per-state with r7 added. In the
  original, r7 is the reload register inside state 9's roster scan
  (counter r1, count r2, record-id address r5, stride r4, list base r8).
  Writing that loop with a block s32 counter reproduces it exactly, but
  then nothing needs r4 any more (the old loop spilled r4/r5 for its
  high-register values) and the total gets worse (2237). The insns that
  force r4 and r5 into the original's set are still unknown. State 35's
  else-branch constant reload is the only other insn of the candidate that
  needs a register above r3 (r5, because value sits in r4 and r3 is live;
  the original reloads into r3 there).

## Lane 32 (2026-12-31)

0x080B8414 stays at 4. The spill set is not the cause: both sides have
{r0-r5, r7} (`SPILL_LOG`), and adding r6 gives 516. The next reload after
case 4's index store tells more than the store itself: the original loads
0x260 for `menu->count` into r2, so its rotation advanced two registers at
the index store (r0 for the 0x25F constant, then r1), where the candidate's
advanced one (r1, because the address pseudo 800 sits in r0). A scratch
agbcc (scratchpad L32/cc, diagnosis only) with `RA_FORCE=800:1` (sets
reg_renumber before reload) and `RL_SKIP=1711` (one extra rotation step
after the address insn) reproduces the function except the trailing
alignment halfword. Forcing only 800 into r1 gives 361 (the 0x260 reload
then takes r1 and the rotation drifts until a cross-jump differs);
spilling 800 (`RA_FORCE=800:-1`) or kicking it out of r0 during reload
makes the constant and the sum share one reload register (`ldr r0;
adds r0,r6,r0`) and grows the frame by 4. So in the original the address
register r1 is itself a reload register (or another reload of that insn
took it) and the frame did not grow; no source shape tried produces that.

0x08046A4C, per-state diff 2103 -> 1932 (SCORE 3220 -> 2650). The
candidate declared every local at function scope. A variable used by
several states is one global pseudo, so its merged live range and refs
decide its register everywhere: state 35 kept index in r7 across its call
where the original has r2. Block-local shadows per state, kept when the
per-state diff drops (16 variable/state pairs, chosen one at a time), give
2080 -> 1965; state 35 alone gave 2103 -> 2080. In state 29 the
original's frame names the variables: spilled pseudos get slots in
pseudo-number order, and the original has sp+76 roster counter (also the
counter of the reversed row reset: the original uses one variable for
both loops), +80 any_learned, +84 unit_job, +88 ability_group, +92
ability_count, +96 learned_count, +100 ability_index, +104/+108 the
roster and equipment increments. Declaring state 29's variables in that
order and counting the row reset with roster_index matches the slots up
to +84 (1965 -> 1948). Block-local context (states 0, 5, 40) and mode
(state 5), where the state assigns them before any use: 1948 -> 1932. Left in state 29: the original's ability loop is
neither strength-reduced nor reversed, so ability_group, ability_count and
ability_index are spilled there; loop.c combines the candidate's two
dest-address givs (combined benefit 11, 56 insns) and reduces them.

Spill set after these changes (0x08046A4C): the candidate's is {r0-r5}
and `SPILL_ADD=7` now makes it worse (1932 -> 1997). State 9's roster scan
with a block-scope s32 counter (lane 31's form) gives {r0-r4, r7}: states
1, 8, 9, 11, 17 and 58 improve, 86 goes 299 -> 469 and the total is 2118.
Adding r5 on top with the diagnostic agbcc (`SPILL_ADD=5`, i.e. the
original's {r0-r5, r7}) gives 2096: 40 states improve (1: 102 -> 75, 37:
35 -> 8, 11: 39 -> 15, ...), and 86 (485), 5 (113), 48 (77), 40 (74), 2,
6 and 21 regress. Those states were tuned under the candidate's rotation,
so the next step is to find what puts r5 in the original's set with that
loop form, then retune 86/5/48/40 with the original's rotation.

## Lane 33 (2026-12-31)

0x0800E268 went from 89 to 28 (plain C, still in undone/, 492 bytes). The
original's row body copies the left edge from r8 into r1 and adds through the
copy (`mov r1, r8; adds r0, r1, r0; ...; adds r1, r1, r0`). Forcing the
original's global registers with the diagnostic compiler (`RA_FORCE`) on the
89 form fixed the loop layout but not the body, so the missing live value is
that body-local copy: it takes r1, the span base r2 and the row address r3,
which leaves left a high register and pushes frame_count onto the stack. A
plain copy is removed by cse2; an inline helper `Offset(u16 v, s16 left)`
called per store re-extends the already sign-extended edge, and combine
(after cse2) turns that into a move, so the copy stays and is born after the
address and the loaded field. With it the loop and its body are exact. The
statement order of the coordinate block (540 orders and spellings scanned)
and two tail changes give the rest: the countdown decrement through an s32
temporary (no 0xFFFF constant shared with the frame compare) and the
plain-frame duration reads through a block-local `const Frame *`. That
commit stopped at 28; the rest closed it (src/unknown/0800e268.c, exact).
agbcc's Thumb port has no scheduler, so the original's x narrowing split
around y's sum is a split in the source (`x <<= 16; ...; left = x >> 16`),
and the top of the shape is read into a local before `y = (s16)y - top`.
The restart store is written in each arm (`state->frame = 0` for flag 2 and
in both duration arms): CSE keeps &state->frame in r2 and the zero in r4 on
every path, and jump2 cross-jumps the copies and the two 999 tests into the
ROM's shared tails.

## Lane 34 (2026-12-31)

0x080B8414 stays at 4, but the cause is now located. A scratch agbcc
(scratchpad L34/cc, diagnosis only, not in the tree) with a `MOVE_DEAD`
knob that moves a pseudo's REG_DEAD note before local-alloc reproduces the
whole function except the trailing halfword when the note of the
`menu->index` address (pseudo 800) is moved from its store (insn 1721) to
any insn after the count's address insn (12807, 12880 or the compare
12808). With 800 live across `&menu->count`, local-alloc ranks the shorter
count address first (r0), 800 takes r1, reload puts 0x25F in r0 and, r1
being busy, the 0x260 reload skips to r2: exactly the original's
`ldr r0; adds r1,r6,r0; strb r3,[r1]; movs r2,#152`. Removing the note
altogether aborts local-alloc. So the original source had a later use of
that address, before the loop test, that disappears without leaving an
instruction; no spelling found (inline setters on the menu pointer, on an
`s8 *` or with an s16 value, the loop test through helpers, `for
(menu->index = 0; ...)`, `0 < menu->count`, `*p < p[1]`, the count read
first). Helper forms that score 327-380 are mostly jump-table shift: a
size-independent diff that drops the table words and branch targets gives
them 15, from a real index reload that cse no longer forwards.

0x08046A4C, per-state diff 1932 -> 1907 (SCORE 2650 -> 2635), all in state
29. The ability loop now has the original's shape (counter in sl,
ability_group spilled at sp+88, no pointer giv): the two pair bytes are
read through an inline `ability_group_byte(u32 offset, const u8 *column)`
called as `(2U * e, ability_group + 2)` and `(2U * e, ability_group + 3)`.
Every direct spelling folds to `(group + 2e) + 2/+3`, two DEST_ADDR givs
that combine_givs merges and reduces; through the helper the sums stay in
registers, DEST_REG givs are never combined, and each is "not worth
while". Alone that gives 1931; with the low bits in their own variable
before the retained bit (`low = progress & 127U; progress &= 128U;
retained_flag = (u8)progress;`, the original's order and u8 truncation)
1907. Left in that body: the original spills ability_index (+100), keeps
the counter byte address in r7 and one 128 constant in r9 (set before the
`& 128`, used by `threshold | 128`); the candidate has ability_index in r6,
the address in r9 and the 128 in r3. A mask variable is substituted by cse.

## Lane 35 (2026-12-31)

0x080B8414 is exact in plain C (8,790 bytes, src/battle/080b8414.c). The
invisible use lane 34 located is the index reset on the loop's entry path.
Case 4's search loop tests the end at the top and resets the index there:

```c
menu->index = 0;
for (;;) {
    if (menu->index >= menu->count) {
        menu->index = 0;
        break;
    }
    if (!func_08099560(menu->parent, menu->units[menu->index]))
        break;
    menu->index++;
}
```

On the entry path the test runs right after `menu->index = 0`, so its arm
stores the same zero through the same address. CSE keeps that store (it
sits after the conditional jump, in its own block), which keeps pseudo 800
live past `&menu->count`; local-alloc then gives the count address r0 and
800 r1, as with lane 34's MOVE_DEAD. After reload the store writes the
value just stored and is gone by the greg dump (reload_cse_regs, the no-op
store case), and jump2 threads the entry test straight to the pop, so the
store leaves no instruction. The `while (index < count) { ...; index++; if
(index >= count) { index = 0; break; } }` shape compiles to the same loop
body but has no reset on the entry path. `do { ... } while (1)` and
`for (menu->index = 0; ; menu->index++)` with the same top test also give
the exact image. Loop shapes judged with the size-independent diff
(lane 34's nd.py): `for` plus `goto found` past a reset after the loop, 13
(the loop hoists `&menu->index` into a preheader copy, which also gives
800 r1, but the copy stays); a guard `if (menu->count > 0)`, 6; neutral
(4): guards `if (menu->index < menu->count)`, `for (menu->index = 0; ...)`,
`!(index >= count)`, `(s32)` casts, bit-field index/count of type s8, and
no-op statements on the index after the reset (`menu->index =
menu->index`, `|= 0`, a second `= 0`, `(void)menu->index`). A self-store of the count (`menu->count = menu->count`) survives
cse, invalidates the known index and is itself removed after reload: 10.

## Lane 36 (2026-12-31)

0x0804DF08 is exact in plain C (254 bytes plus 2 of trailing alignment,
src/unknown/0804df08.c), with one disclosed lever. The diagnosis went in
three steps. (1) With the current pointer computed before `following =
index + 1` (the original's order), index dies at that add and takes r1;
`MOVE_DEAD` inside the loop-top block does not help. (2) A real use of
index after the loop (a volatile store) gives the original's whole loop
except that index and following swap r2/r3; `RA_FORCE=25:2,26:3` on that
form leaves only the store, and `LA_REFS=25:10` gives the order: the
original has index live through the loop tests to the exits (so it
conflicts with the r0/r1 time and cursor temporaries, and following,
live to the latch, conflicts with it), and index allocated before
following. The `mov r1, r9` reload of blend is then reused for `next`
without any pseudo copy of blend (lane 18's hypothesis is not needed).
(3) The use must cost nothing: `(u16)value >> 16` is folded to 0 only by
combine (nonzero_bits), after life analysis, and combine does not shrink
the live-at-start sets. `current + Zero(index)` in the test right after
the loop keeps index live; recompute_reg_usage does not count the folded
use, so index keeps 8 refs over 54 insns (priority 4444) and following
(12/22 = 5454) still went first. `Zero(following)` in the last-keyframe
arm lengthens following to 37 insns (3783) and gives the original's
order. The four combinations tried are exact (pinned agbcc, trailing 2):
Zero(index) in the post-loop test or in the loop's time-hit arm, and
Zero(following) in either store of the last-keyframe arm or in the
second store's address. Near misses on the way: `if (index != 2)` instead of `if
(current != 0)` (right live range, but its compare stays: 7 off), uses in
the loop latch (folded before flow, no effect), uses in the next==0 arm
of the loop (34 off).

0x08046A4C, per-state diff 1907 -> 1877 (SCORE 2635 -> 2605), all in
state 29. The row reset ORs the literal (`.unit |= 0xff`; through the
function-scope `unset` variable the 0xff took r8 and the counter r3, the
original has the counter in r2, 0xff in r6 and the zero in r3): 1891.
any_learned = 0 after unit_job, the original's store order: 1886. The
equipment halfword and the progress counter address through inline helpers
that keep the base sum first (`unit_halfword(2U * e, unit + 42)`,
`unit_byte(ability_index, (u8 *)unit + 64)`), as lane 34's pair-byte
helper: the original's `adds r0,#42; adds r0,r0,r1` and `adds r0,#64;
adds r7,r0,r6` shapes, 1877. Forcing the three pseudos lane 34 named
(`RA_FORCE` ability_index spilled, the counter address r7, the 128 constant
r9) changes the diff by at most 1 and grows the frame, so they are not the
rest of state 29; its first difference is now the reload register of the
0x4c4 constant before the CpuSet call (candidate r2, original r0, which also
makes the original recompute `add r0, sp, #28` for the argument), i.e. the
reload rotation entering the state.

## Lane 37 (2026-12-31)

0x0807D240 is exact in plain C (1,706 bytes plus 2 of trailing alignment,
src/unknown/0807d240.c), from 249 off. Lanes 13-20 had read the gap as
cross-jumped `*state` tails; those were a consequence. The real
differences were in states 0/1 and 2, the two copies of the choice-list
loop, and their size and reload counts moved everything after them.

1. The original's loop reloads the two field offsets (0x1C19 and 0x1134,
   both into r7) on every pass; the candidate hoisted them. The `.loop`
   dump shows why they cannot stay inside for a plain loop: a movable is
   kept in the loop only if `threshold * savings * lifetime < insn_count`,
   and with threshold 24-26 (no call in the loop) a one-use constant in a
   21-insn body is always moved. In an inline function's body the copied
   insns have the constant substituted into `(plus reg const)` (integrate
   maps the offset register to its value), so the constant is no movable
   at all and is split by reload, which is what the original shows (the
   same reload register for both offsets). An inline helper for the whole
   loop (`FillChoices(ids, count, &selected)`) matched the offsets and the
   cross-jumped tails at once (249 -> 144).
2. The ids array must stay a frame address inside the loop (`mov r0, sp;
   adds r0, r3; adds r0, #8`): passed to an inline it became a hoisted
   pseudo, because the array is at frame offset 0, so the argument expands
   to the frame register itself, which expand copies into a pseudo (no
   FIXED_BASE_PLUS_P constant equivalence; a `u8 *const` parameter does not
   help). So the loop stays in the caller and only its body is inline
   (`AddChoice(i, id, sel)`), with the clear and the enumerate call in a
   second helper (`GetMapBackgrounds(ids, sel)`).
3. The selection pointer: the original computes `sp+264` once, stores the
   zero through a copy of it and copies it to ip before the loop for the
   later call. `sel = &selected; i = 0; count = GetMapBackgrounds(ids, sel);`
   with `sel` passed to AddChoice (the later call still takes
   `&selected`) gives exactly that, and i shares the zero register with
   the cleared selection. `i = 0` after the call, or `sel` taken after it,
   left a fresh zero for i (45-50 off); `sel` used for the later call too
   was 480. An `int id` local avoids the copy an `u8` local or parameter
   adds.
4. State 3 was then 14 off: the zero, the 0x1131 offset and the 0x2E1C
   display offset in r6/r8/r5 instead of r5/r6/r8. `LA_REFS=84:3` (the
   display offset, 4 refs) gives the original: its use in the
   DRAW_CHOICE_ROWS call was counted twice because the macro was a
   `do { } while (0)` (loop depth 2). Written as a plain `{ }` block the
   function is exact; lane 20 had tried that on the old loops and lost 4
   bytes to cross-jumping.

Measured with a size-independent diff (pc-relative literal offsets and
branch targets normalized, per state) so that shifted code does not hide
progress: 189 -> 81 (whole-loop inline) -> 53 -> 15 -> 0.

0x0806D664's plain-C alternative (undone/0806D664.nopin.c) is now plain C
with no asm at all, 291 -> 213: the two `ldrb` asm statements as field
reads, the state parameter used directly (the state_input/state copy pair
cost a `mov r9, r8`), and in case 21 `label_index = label_base +
Zero(item)`, which keeps the 0x2AF label base a one-use constant at loop
time so loop.c leaves it in the reward-row loop (life 4 against 47 insns
with a call had hoisted it). Next there: the original's constant copy
(`adds r4, r1, #0` before the suffix load), then the duplicate dialog-wait
cases 81/103 that cross-jump here.

## Lane 38 (2026-12-31)

0x0806D664's plain-C alternative (undone/0806D664.nopin.c, no asm, no
pins) went 213 -> 17, and it is now the original's size (2,700 bytes). The
pinned primary is 73. Steps, each measured with the size-independent diff:

1. Case 121 as the original reads it: one `u32 *cell =
   &gRewardControllerAddress` for the whole case and every controller
   access through `*cell` (the cell gets r9, each read a low reload), the
   item_window offset `0x1690 | Zero(*cell)` so cse keeps it in a register
   (r4 across UpdateWindow), the y byte read through the variable that
   held its offset, the x byte through an inline helper. 213 -> about 425 at
   first, because `state` then lost r8.
2. GR_LOG showed why: the shared `category` variable (cases 21, 100, 121)
   had no r4 conflict when it was allocated, took r4, and state took r7. The
   diagnostic agbcc with `RA_FORCE=28:7,27:8,682:9,697:10` (category,
   state, cell, item_vram) gave 57, and `LA_REFS=28:2` gave 45 with no
   other change. The plain-C equivalent was case 100: the old candidate
   reused one `working_address` for the definition base and the price
   address. With a separate `u32 *price_address` category takes r7, state
   r8, the cell r9 and item_vram sl (51), and with `save = &gRewardSave`
   for both the reward list and the parameter block, 45. This also fixed
   the duplicate dialog-wait cases 81/103: they cross-jump into case 121's
   store tail once that tail's reload register is the original's r4.
3. Order of loads in case 121's category block (definition base, save
   base, then the controller): 25 -> 17.

Left (17): (a) case 21's constant copy (`ldr r1, =0x2AF; adds r4, r1, #0;
ldrb r2, [r5, #1]; adds r4, r4, r2`; ours `ldrb r4, [r5, #1]; ldr r1;
adds r4, r4, r1`), which shifts the jump table word and the literal
pool alignment. cse rewrites `label += suffix` into `suffix + base`, and
when cse is blinded with Zero, combine folds the constant into the add.
A base assigned before the loop keeps `(plus base suffix)` to reload but
global gives the base a high register; with its priority lowered
(`LA_REFS`) the add is reloaded as `adds r4, r1, r4` with the suffix in r4.
regmove cannot be the source of the copy (three-register adds have no
matching constraint). (b) case 121's x read. With `offset += 16` in place
the instructions are the original's, but the reload rotation after
FillTiles is three steps behind. A scratch agbcc with `RL_SKIP=<uid>:3` at
the y-offset reload makes case 121 exact, which places the missing reloads
between the y-offset reload and InitializeMenuListForWindow's 0x1690 reload. The helper
form used now trades that for a copy (`adds r0, r4, #0; adds r0, #16`) and
a reused r4 for 0x1690.

0x08082AEC and 0x080B351C: the nopin alternatives are now asm-free. The
register-copy and add asm statements are written as plain assignments and
additions. 0x08082AEC: 731 -> 554 (pinned 577; size-independent 944
against 870 pinned). 0x080B351C: 674 -> 635 (pinned 386; size-independent
1058 against 412). For 0x080B351C the pinned registers (clear_mask r1, the
record cell r8) carry most of the match; the next step there is the cell
pointer pattern of step 1.

## Lane 39 (2027-01-01)

0x0806D664 is exact in plain C (src/unknown/0806d664.c; the pinned primary
and the nopin alternative are gone from `undone/`). From lane 38's 17:

1. Case 21's constant copy (`ldr r1, =0x2AF; adds r4, r1, #0; ldrb r2,
   [r5, #1]; adds r4, r4, r2`): the label index is an `u16`,
   `label_index = 0x2af + rule->text_suffix`. The sum is then built from an
   HImode constant register (`movhi`) and a paradoxical SImode subreg of the
   QImode suffix load; combine does not fold the HImode constant into the
   add, and reload loads the constant, copies it into the destination and
   reloads the byte. 17 -> 6. Neutral (17): u16 or s16 locals with `+=`, an
   u16 inline helper, an u16 base parameter, a base assigned before the loop
   (with or without Zero), the suffix variable reused for the base.
2. Case 121's x read: a plain `controller->item_window.x`. Its 0x16A0
   constant is a reload of its own; with the offset pseudo dead after
   UpdateWindow the round-robin reaches r4 (r2 and r3 are live), and
   reload_cse's move2add turns `ldr r4, =0x16A0` into `adds r4, #16`
   because r4 still holds 0x1690. That is the original's code and the three
   extra rotation steps lane 38 measured with RL_SKIP. 6 -> 1.
3. The last difference was not a layout shift: case 20's CreateLayerBuffers
   takes controller + 0xB54 (a literal the original has, 0x00000B54), not
   primary_image (0x1508, which case 21 uploads). Every earlier candidate,
   the pinned one included, had this wrong field. 1 -> exact.

Lesson: when the only difference left is "a jump table or pool word", read
the two words (`cmp -l` of o.bin and t.bin in the quick_match work
directory) before treating it as a consequence of code size.

## Lane 40 (2027-01-01)

Pool / callee / field sweep over every remaining candidate with the new
`tools/pool_diff.py` (tests/test_pool_diff.py). It reads the quick_match
work directory and reports, as sets, the constants (pool words plus values
derived from them in straight-line code, frame offsets left out), external
call targets, (opcode, offset) of non-sp memory accesses and movs/cmp
immediates that only one side has.

Results (all candidates and alternatives in undone/index.json except the
ARM routine and the two without a candidate):

- 0x080B5A08: three wrong callee bindings (real bugs). PendingEffect was
  bound to 0x08024ABC (SetCursorMode's address), RefreshCursorActor to
  0x0802D704 (CloseUnitTask's) and PlayService to 0x0802D72C
  (GetUnitTask's). The original calls 0x080B4C90 (HasPendingBattleEffect)
  four times after FindActor, 0x080B5880 (context, x, y) twice, and
  0x08141540 (PlaySound, argument 104) six times; the candidate's call
  counts per name matched those exactly. Rebound (PlayService renamed
  PlaySound): 3118 -> 3113. The remaining constant differences are
  addressing forms (the candidate folds `base + k` into one literal, the
  original adds the immediate to the base), not fields.
- 0x08046A4C: no wrong field; two source forms the immediates exposed
  (per-arm sums in unit_message_base, bitfield clears of the node flag
  bits): per-state diff 1877 -> 1821.
- 0x08082AEC: no wrong value; `cmp #12; bgt` against the original's
  `cmp #13; bge` in the state dispatch says the original was a switch.
- 0x0807C28C, 0x080AF230, 0x080B351C, 0x08134B88: nothing only on one side
  (only use-count differences).

0x080B351C's plain-C alternative (undone/080B351C.nopin.c): 635 -> 491
instructions off, now the original's size (3,248 bytes); size-independent
diff 371 -> 289. The extra saved register (r8-sl against r8-r9) was the
record-count address context + 0x1536, which cse and loop.c kept in r7
across the state 1, 2, 11 and 12 loops (GR_LOG: all low registers in
conflict for the callback cell). The loop-end count read as
`*(u16 *)(context + (0x1536 | Zero(index)))` is reloaded at each test as in
the original and the prologue matches. Then the 0x08021DE4 clear-mask
argument as `Zero(index)` (the zero was shared with the callback's stack
zeros), the state-2 fade counter in its own variable, a goto into the
state-4 finish block (the original does not repeat the test) and s8
coordinates. Left: the state 2/11/12 loops allocate the active cell before
the stack zero (2 refs / 31 insns against 3 / 58), so the cell takes r7 where
the original has zero r7, cell r8, callback r9; the reload rotation after
the bitfield stores at 0x03000940.

## Lane 41 (2027-01-01)

0x080B351C is exact in plain C (src/battle/080b351c.c, 3,248 bytes; the
nopin alternative went 491 -> 154 -> exact, the pinned primary is removed).
In the order they mattered:

- The state 2/11/12 record loops as `do { } while (index < count)` inside
  the existing `if (index < count)`. Goto loops have no loop notes, so flow
  counts every ref with depth 1 and the active cell (2 refs / 31) outranked
  the stack zero (3 refs / 58). With loop notes the zero's two uses inside
  the loop are weighted, the zero gets r7, the cell r8 and the callback r9
  as in the original. State 1 stays a goto loop: as a do/while, loop.c
  hoists its stack zero into a callee-saved register, which the original
  does not (its zero is `movs r1, #0` inside the loop). A `for` loop with no
  explicit hoisting is worse (loop.c hoists only the callback).
- The state half 0x157C and the flag half 0x153C written through a
  `u32 value : 16` bitfield. The bitfield store emits a zero mask register
  that cse reuses for the next zero in the block: in state 11 the original
  sets `movs r2, #0` before the state store and stores it into bldalpha_lo;
  in state 9 the `^= 1` leaves the zero that is the last stack argument.
- Node fields +8/+10/+12 stored through struct PackedCoordinates bitfields
  (s32 base type). A `*(u16 *)` store does not alias the u32 cell read under
  the type-based alias rules, so cse kept the parent pointer; the bitfield
  store does, and the original's re-read of the cell after the strh follows
  (states 4, 5 and 10; 313 -> 186 with the reload rotation after it).
- Variables set several times (`result`, `active_record`,
  `active_node_address`) are one pseudo each: global-alloc put them in r3
  and every use became `ldr r3, [r4]; adds r0, r3, #0`. Block-local reads or
  the read directly as an argument give the original's `ldr r0, [r4]`.
  The state-12 fade counter in its own variable (as lane 40 did for state 2).
- Argument and load order: the coordinate bytes as direct `(s8)p[246]`
  arguments (as s8 locals both addresses were formed before the loads); the
  0x3E/0x42 field copies through a block-local value (load, then the
  destination address); the state-3 call with `(s8)source[31]` and the item
  read as arguments.
- The last two: state 1's fourth blend store (`bldalpha_hi = 0`) reused the
  first bitfield store's zero mask and lost the `adds r1, #1` address
  chain; the original materializes `movs r0, #0` after the volatile read. A
  `u8 alpha_off = 0` set before the fade test (another extended basic
  block) is a pseudo that global-alloc spills (it lives across calls), so
  reload rematerializes the constant at the store. The same for the clear
  callback in state 7: `u32 clear_size = 396` at the top of the state puts
  the 396 after the context argument (`adds r0, r6, #0; movs r1, #198;
  lsls r1, #1`), where a literal is precomputed into a pseudo tied to r1
  before it.

## Lane 42 (2027-01-01)

0x08082AEC, plain-C alternative (undone/08082AEC.nopin.c): 553 -> 58
instructions off, now at the original size (2,744 bytes).

- The dispatch is a real `switch`. The original's balanced tree is gcc's case
  tree for sixteen labels: 0..13, 99 and two break-only labels, 12 and 255.
  stmt.c `expand_end_case` emits a jump table unless `range > 10 * count`
  (14 labels over range 99 give a table, +368 bytes); 255 makes the range
  255 > 160. `balance_case_nodes` then splits at 7, 3, 1, 5, 11, 9 and, with
  12 present, at 13 for {12, 13, 99, 255}, which gives the original's
  `cmp #13; bge` to the 99 test and a direct default jump for 12. 553 -> 552
  with every body unchanged (the goto tree had only one compare wrong).
- One variable per assignment for `root` (20 sets), `index` (4), the stride
  copies inside states 3 and 4 and state 6's row pointer: 552 -> 292.
- State 2's panel address before the container (the container read as
  `root + 0x2cd0 + stride` through a base variable), the 0x43A/0x43B copies
  in states 10 and 11 through a local (the original reads the source first):
  -> 281.
- State 10's two zero stores (byte 0x1D04, halfword 0xC0C) from one `u32`
  value assigned in the first store: the original's single zero register, and
  r5 joins the reload set, so the reload rotation of every earlier state
  follows: -> 98. Phase stores as `*((u8 *)root + stride + 0x2cba)`: -> 91.
  State 3's 0x08081960 and 0x08017B50 arguments in member form: 58, 2,744
  bytes.

Left (register-normalized, 7 lines): state 4's COPY_ORDERED allocation
(original output r6, words r4, order r5, word address r3; the candidate has
state 1's order), the `owner * 204` phase stores of states 99, 1 and 0
(root and the 204 constant swap r0/r1), state 3's second selection argument
(see patterns.md lane 42) and a handful of reload registers after them.

## Lane 43 (2027-01-01)

0x08082AEC, plain C: 58 -> exact (2,744 bytes), selected as
src/unknown/08082aec.c (CoreScene34_00082AEC) with its callee bindings in
asm/interfaces/08082aec.s; the pinned primary and the alternative leave
undone/.

- State 4's ordered copy as a plain block (the other three copies keep the
  do/while statement form): the loop notes had lifted the copied pointers
  above the stack address (58 -> 50).
- The fresh `owner * 204` phase stores of states 99, 1 and 0 through a byte
  pointer (`p = root; p += owner * 204; p[0x2cba] = v`): root r0, product
  copy r1 as in the original (50 -> 38).
- State 4's first selection read through `data_03002818` directly (the row
  product before the root load), the repaint count as `stride + (u32)root`
  (38 -> 33); state 3's first selection argument as `stride + (u32)root`
  (the count in member form shared 0x2C88 with the loop).
- State 3's count: `record = (u8 *)(stride + (u32)root) + 0x2c88` and
  `record + 0x78`, which cse folds into a fresh 0x2D00 (a literal 0x2D00 is
  always shared with the first call's register); the 0x2D10 flag pointer
  advanced in place so the count recomputes `stride + root`; the flag or-ed
  as `u32` with the constant as the tied operand; the refresh block's two
  cursor sums stride-first (33 -> 4).
- The two cursor rows of state 3's refresh read at the literal 0x2D20: a
  reload, rewritten by reload_cse as the original's `adds r5, #152`, and the
  one reload-rotation step the last two reloads were missing (4 -> exact).

Diagnosis: agbcc_diag `GR_LOG` for the copy's allocation order; the RTL
dumps (`-dr`, cse2, combine, lreg) for where the 0x2D00 register came from;
the lane 38 scratch agbcc (`RL_LOG`, `RL_SKIP=1618:2`) for the rotation.
Rules in patterns.md (lane 43).

0x08046A4C (Target 2, started): lane 42's one-variable-per-set rule does
not transfer wholesale. Splitting every set of `context` (17 sets), `index`,
`value` or `record` is worse (per-state diff 1852, 1824, 1888, 1961 against
1821); a renamer that splits one set at a time (only sets whose uses stay
inside their case) kept greedily gives 1810 (three splits: the context copies
in states 13 and 0, state 31's named unit; score 3238 -> 3227, same size).
State 0's two row pointers reach 1801 but the function loses 4 bytes.

## Lane 45 (2027-01-01)

0x08046A4C (undone, plain C): per-state diff 1810 -> 1313 (casediff, default
counted once), score 3227 -> 1863, 12,700 of 12,756 bytes. Rules in
patterns.md (lane 45). In the order they mattered:

- set_state in both arms of states 8 and 10. The original keeps one store
  tail per arm and jump2 shares only the last two insns (1810 -> 1728).
  State 54's counter as a post-increment (-> 1722).
- State 9's roster scan on a block s32 counter, then another greedy round
  of one-variable-per-set splits (states 0, 5, 13, 30, 31, 35, 40): the
  spill set gains r7, as the original's {r0-r5, r7} has it (-> 1667).
- State 40's early exits as two tests with a store each, state 85 with one
  store per outer branch, state 27's NEXT_STATE as an if/else (-> 1521).
  The RETURN_STATE re-read of states 78/81 through a volatile access
  (-> 1510).
- The random pick straight into CHOSEN_INDEX in states 3, 4, 5 and the 15/16
  macro (-> 1441). RECORD_PROPERTY through a block local in states 3, 5
  and 9, RECORD_ID written out in 3 and 5, and state 9's record as its own
  variable (-> 1381); states 2 to 17 then follow the original's reload
  rotation.
- State 48's first two state stores through its context local (-> 1330).
- State 1's six clears as one chained assignment (-> 1313).

Left: state 86 (425; the mission id sits in r1 where the original has r0,
and the volatile-reloaded flag in r8 where it has r6), 29 (114), 20 (92),
31 (76) and 13 (76). In 13 the context is in r1 where the original has r2,
so its constant 1 is in r5 and the tail cross-jumps into another state's
tail instead of state 30's. State 0 starts the rotation one step off: the
original rematerializes the zero around the stop-sound call, the candidate
keeps it in r5. States 31-35 and 78-255 are one step off too. Tool:
scratchpad L45/rot.py lists the slot-parameter reload registers per state,
for the original and the candidate side by side.

## Lane 44 (2027-01-01)

0x080A5B98 (BattleCallbackProducer_000A5B98, 5,000 bytes) had no candidate:
the retained file was a 24-byte trampoline. A fresh reconstruction from the
disassembly (undone/080A5B98.c, plain C) compiles at the original size and
is 19 instructions off (first draft 1101). Rules in patterns.md (lane 44).
In the order they mattered:

- The kind dispatch of phase 10 as a switch with the default first and a
  goto to the common part, the per-mode phase stores with both pushes in
  each arm, the kind tail as a case-range switch (1101 -> ~950).
- PUSH over a {phase, depth} struct (depth addressed as phase + 2, so the
  depth store does not force a phase reload) and the pushed phase through a
  promoted u16 local after the slot address (-> 716).
- The 0x33C4 selection struct is 0x38 bytes, not 0x36: every offset after
  it was 4 off (-> 580). Phase 35 as if/else with the increment arm last
  (-> 504).
- `for (;;)` again once every returning block starts at a case label, count
  loops as inline helpers (-> 475), PUSH as a `{ }` block with the slot
  store in an inline helper: the folded stack base is one gcse expression
  and lands in r9 exactly as in the original (-> 129).
- Phase 30's kind switch default first, the action result at +0xC, the
  s8 helper result widened once, a mover copy in phase 11, phase 19's own
  variable (-> 19).

Left (pool_diff: no constant, call, field or immediate differences):

- Reload rotation, one step: with the L34 scratch agbcc, `RL_SKIP=8856`
  (one extra step after the prologue loop's first count test) makes
  everything after the prologue loop's second test match, so the original
  has one more reload, taking r1 while r0 is busy, between that test
  (insn 527) and the ldrsh of `sequence->unknown_06` (insn 775). The asm in
  that range is already identical; the only spots where r1 could be a
  reload register are the flags loads before `flags |= 8` and
  `flags &= ~0x40` (REG_EQUIV replacement needs the load and the use in
  different blocks). `u32`/`s32` locals for the 0x40 clear move the
  rotation by two, not one.
- Phases 20 and 24: `flags |= 8` / `|= 0x10` right after testing the same
  bit. The original ORs with the constant as the tied operand
  (`adds r0, r3, #0; orrs r0, r1`); cse orders the two registers by regno
  and the test's constant pseudo is created after the flags load. A u16
  variable for the bit gives the right ior but then the test's AND shares
  it (`adds r0, r3, #0` instead of `movs r0, #8`).

## Lane 46 (2027-01-01)

0x08046A4C (undone, plain C): per-state diff 1313 -> 668 (casediff, default
counted once), SCORE 1863 -> 1296, 12,704 of 12,756 bytes. Rules in
patterns.md (lane 46). In the order they mattered:

- State 86 re-reads its node fields where the candidate had variables.
  These are the pending byte, the mission ids and the mode byte. cse reuses
  the test's QImode/HImode load, and the later zero_extend becomes the
  original's copy (`ldrb r0; ...; adds r1, r0, #0`). The CpuSet destination
  and the auxiliary-record call now read CURRENT_CONTEXT, where they had the
  function-scope context. That context held r6 through the state, and sf
  moved to r7. The scene halfword is now a sum, and the progression field
  goes through a block local (1313 -> 938).
- State 18's dead `(u8)(mode - 4)` comes from two identical NEXT_STATE
  arms, which jump2 merges after flow has run. State 13's time test now
  reads in the original's order, and its entry halfword comes from u32
  byte locals (regmove otherwise copies the shared constant 1). The entry
  now has a block-local context (-> 859).
- State 20: a chained CURRENT_DEFINITION = definition, an arm-local
  definition, the count through an inline, and IT03_SetInterfaceParameter
  in both arms. States 11 and 12 pass the message straight to the call
  (-> 761).
- State 31: entry and count pointers, with `abilities[(*entry_byte)++]`
  (-> 747). State 35 added 1 to an uninitialised value; it now uses the
  counter it read. A greedy split round added state 86's last record pool
  (-> 736).
- State 9's store goes through a structure, whose alias set makes the node
  be read again. The record ids use hi-first byte locals (-> 693). A
  `(u16)` cast around the id helper loads the RECORD_ID address first
  (-> 668).

What is left:
- The entry still swaps r4/r5. RA_FORCE on the selector and the context
  fixes it, together with state 13's start.
- State 0's zero is spilled and rematerialized in the original.
  `RA_FORCE=<zero>:-1` reproduces it; no plain C form was found.
- State 29 is unchanged at 114. The others are 31 (63: text-buffer base
  and base + 256 in r6/r8), 86 (54), 1 (52), 35 (35: the &high/&low/flags
  order), 85 (34), 13 (34) and 32 (33).
- The frame is 108 bytes where the original has 112: one spill slot
  fewer.

Tools: scratchpad L46 (m.sh and dm.sh, the diagnostic compiler with
environment switches; nd.sh, a register-normalized diff per state; gw.sh,
RTL dumps and GR_LOG; greedy.sh/drive.sh; rot.py).

## Lane 48 (2027-01-01)

0x08046A4C (undone, plain C): per-state diff 668 -> 558, SCORE 1296 -> 1155,
12,736 of 12,756 bytes. Rules in patterns.md (lane 48).

- State 29's learned count is a `u8` and the row index post-increments it
  (`abilities[learned_count++] = ability_index`). The original computes
  `(u8)(n + 1)` and stores it before the row address; the explicit
  `n = (u8)(n + 1)` after the store came after it (668 -> 639).
- State 31 reads the text-buffer base into a local after the count test
  (`text = gProgressionText_02003CB0[0]`) and passes `text + 0x100` for the
  name buffer. `gProgressionText_02003CB0[1]` was its own literal. The base
  now lives in a register as in the original. States 27, 28 and 33 are
  exact again, because the literal pool moved back into place (-> 601).
- State 1's 0xffff store goes through ProgressionRosterNode, so the node is
  read again after it, as in the original (-> 595).
- State 85 shares one SImode zero between the first two node stores and
  the else branch's record-id store (`node[169] = cleared = 0; node[174] =
  cleared;`), which the original keeps in r5 across both calls. The clear
  loop goes through `unit_byte(4U * word, node + 36)` (base sum first).
  Together: -> 589.
- ProgressionRosterNode now spans the record id (+32), the 16 record words,
  +166 and the mode byte (+169). State 85's first record-id store and its
  mode store go through it, so the node is read again after them (-> 579).
  Routing the +166 store through it too changes the reload set, and state
  1 goes to 174 (706 overall).
- State 0 clears the row byte through an s8 lvalue (`*(s8 *)phase_row &=
  ~0x18`). That is a QImode AND with the original's -25 (`movs #25;
  negs`). The bitfield form lane 34 tried regressed states 0 and 1; this
  one also gains in state 1 (-> 575).
- State 86 builds its scene halfword from u32 byte locals as `(hi << 8) |
  lo`, which gives the original's orrs into the shifted register (-> 571).
  Its mission index takes the low part shifted where it is read (`u32 lo
  = definition[2] >> 6, hi = definition[3]; f(((hi & 15U) << 2) | lo)`),
  in both arms (-> 558).

What is left, per state:
- State 29 (85): the frame is still 108 bytes where the original has 112.
  The original spills ability_index at sp+100, as well as ability_group
  (+88) and ability_count (+92). Its ability body has one more live value:
  threshold stays in r5, a copy of it in r1 serves the two compares, and
  the 128 constant is in r9. With the progress/retained split (the loaded
  progress keeps the retained bit and the new value is its own variable),
  `RA_FORCE=<ability_index>:-1` gives 643 and the original's frame. On its
  own the split gives 929, because ability_group then gets sl and the slots
  shift. No plain-C form produced the threshold copy. Tried: a re-read
  through the row pointer, a `u8` threshold, and a block-local copy, which
  cse folds away.
- Entry: GR_LOG shows pseudo 39 as the function-scope `state`. It covers
  both the deferred selector and the dispatch (6 refs over 15 insns), so it
  is allocated before the entry context (pseudo 60, 3 refs over 9) and takes
  r4. A block-local selector, `switch (SLOT_STATE(slot))` or a separate
  dispatch variable each splits it. The context then gets r4, but the
  selector moves to r2 and state 13 gets worse (664).
- State 31 (58): a second variable for base + 256 gives the original's
  shape (both set right after the test), but in r8/r9 where the original
  has r6/r8, and the entry pointer is in r6 where the original has r7 (646
  overall). Declaration order makes no difference.
- State 32 (35): `if (++CURRENT_CONTEXT[133] > 24) NEXT_STATE = 27; else
  NEXT_STATE = 30;` gives the original's shape (35 -> 6). The first
  constant reload then takes r0 where the original has r5, and 27/28/33
  move (601).
- State 0's spilled zero: as before.
- State 35 (35): with counter_high used as the value (no copy) the shape is
  the original's, but &high/&low/flags land in r7/r6/r5 where the original
  has r6/r5/r7. The flags address is a gcse pseudo (5 refs over 140 insns)
  and is allocated first. Even with RA_FORCE on all three, the state is
  still 20 off and state 36 no longer cross-jumps its tail (647; 651
  forced).
- State 86 (37): in the mode-7 branch the original keeps the
  CURRENT_CONTEXT address in r5 across the auxiliary-record call. The
  candidate does not allocate that pseudo and loads the address from the
  pool again after the call.
- State 0 (32): the zero for DISPLAY_READY and 0x7b4. A function-scope u32
  zero gets r7 from global alloc; a block-local u8 or u32 set before the
  test is merged by cse (575 either way).
- State 13 (34): the original materializes 0x7b8 with `movs; lsls`,
  because r7 holds the context address there. The candidate derives 0x7b8
  from the 0x7b4 it has in r7, which follows from the entry rotation.
- A greedy one-variable-per-set round on 601 found nothing.

Tools: scratchpad L48 (copies of the lane 46 scripts; v29.py, a state 29
block substitution helper; perm.py).

## Lane 50 (2027-01-01)

0x08046A4C (undone, plain C): per-state diff 558 -> 544, SCORE 1155 -> 1142,
12,720 of 12,756 bytes. Rules in patterns.md (lane 50).

Correction: commit feddfd0c reported 524. That version dropped state 1's
`context = CURRENT_CONTEXT;`, but state 1 reads `context` twice more after
its switch, so on that path the function-scope variable was read without a
set. The compiler took it as live from the function entry, which changed its
conflicts everywhere. That is not valid C for this function and is reverted
here. Check every later read of a variable before dropping one of its sets.

- State 86, mode 7: the pending-record clear repeated in each arm of the
  live/auxiliary if/else, as in modes 6 and 4/5. The do/while macro after
  the join ended cse's block there, so the address pseudo died in the arms
  and the clear loaded it from the pool again. Now it stays in r5 across
  the call as in the original (37 -> 15), and state 53 keeps its length
  (16 -> 2): 552.
- Greedy one-variable-per-set round: state 85's record-id context as its own
  variable: 544. Nothing else in the other shared variables.

State 29 (85), measured but not kept: the two compares through `u8 limit =
(u8)threshold` give the original's threshold copy (`adds r1, r5, #0`). With
the retained bit kept in the loaded progress (`retained_flag = progress &
128U`), the new count as its own variable (`gained`) and the learned row
through CURRENT_CONTEXT directly, state 29 goes to 52 and the frame to the
original's 112 bytes. But the function-scope `context` pseudo then moves from
r6 to r4: its state 29 set no longer overlaps the pseudos in r4/r5 (GR_LOG
`conf` 0x3f -> 0x0f). States 1, 13, 19, 48 and 53 move with it: 649 on top of
544 (685 with the context set kept in the learned branch). On the 558
version, RA_FORCE of the context and two state 1 gcse pseudos (412, 422) to
their old registers with the new state 29 gives 533, and forcing the other
moved pseudos too gives 528: the form is worth about 30 once the context
register stays. In that form the original spills ability_index (+100) and
keeps ability_entry in sl, the counter address in r7, the unit in r8 and the
128 constant in r9; the candidate ranks ability_index (20 refs over 49
insns) above ability_entry (22 over 140). RA_FORCE with the original's four
gives 45 for the state. The rest is reload: the original's ability_index
load goes through r6 (inherited by the later uses up to the row store,
across the call), the forced candidate's through r0, and the original loads
128 again for the AND (`movs r0, #128` after `mov r9, r0`).

Setting the function-scope context at the entry (state 1 then reads the
entry value) gives 546 but score 1384; a fresh variable or a CURRENT_CONTEXT
re-read in state 1 gives 618.

Tried without gain in state 29: `(u8)(progress & 128U)`, a u8 retained_flag
or gained, `progress &= 128U; retained_flag = (u8)progress`, a `mark = 128U`
variable, do/while(0) around the counter accesses (identical), `128U |
Zero(progress)` on the AND or the OR (state 1 to 181, rotation), the
function-scope ability_index. State 48 (the original loads the context
address into r4 before the IP03_CountUnitSlots call and the context into r1):
a block-local context or node, or the call inside the store, no gain. State
31's `name_text = text + 0x100` variable: 572.

Tools: scratchpad L50 (the L48 scripts re-pointed; run.sh/gen.py apply
replacements and score; cmpst.sh compares per-state diffs; rtl.sh writes
diagnostic dumps and GR_LOG/SPILL_LOG).

## Lane 47 (2027-01-01)

0x080A5B98 (BattleCallbackProducer_000A5B98) is exact in plain C
(src/unknown/080a5b98.c, 4,998 code bytes; the range's trailing `0000` pad is
not the module's, `trailing_alignment_bytes: 2`). From lane 44's 19:

- The prologue's 0x100 test clears the flag in each arm
  (`if (sequence->unknown_06 == 0) clear; else if (!func_080A5A7C(...)) clear;`).
  The "missing reload" was not a reload: in the original the first arm reuses
  the flags value still in r1, so r1 is live over the ldrsh of
  `sequence->unknown_06` and its offset reload takes r2. That one change fixes
  the branch target and every later rotation difference (19 -> 4).
- Phases 20 and 24 set their bit inside the negated test
  (`if (!(battle->flags & 8)) { battle->flags |= 8; ... } else POP();`):
  combine then builds the OR with the test's constant as the copied operand
  (4 -> exact). Rules in patterns.md (lane 47).

## Lane 52 (2027-01-01)

0x0808D624 (Registered39_0008D624, a 19-state task step over the owner
records) is exact in plain C (src/items/0808d624.c, 6,224 bytes, no pad).
From lane 49's 258 (8 bytes long):

| Step | Score | What |
| --- | ---: | --- |
| state 19 left column | 88 (diag) / 82 | agbcc_diag `AGBCC_QTY_DUMP` showed the state's id quantity ranked after three call-crossing quantities with r4-r6 taken, and no quantity of the function ever gets r7 from local-alloc; `LA_GLOBAL` on the left column's pseudo gave 88 and the original's size. So the left column is a global pseudo in the original (r7): one local for the left column and the following mark loop's counter (82). The function-scope `i` instead: 757 |
| state 19 mark store | 78 | a u8 result with `if (r) r = 1` (the `? 1 : 0` and `!= 0` forms give `negs; lsrs #31`) |
| state 19 grid | 59 | the inner loop counts columns up with `column * 4 + 1` as the x argument; gcc reverses the counter and strength-reduces x, so the preheader holds the reduced inits in the original's order (`x = 1` between the givs, the counter's 6 last) |
| state 19 mark store | 46 | `if (f(n + 2, id)) marks[n] = 1; else marks[n] = 0;` (state 19 exact) |
| states 20, 12, 5 | 34 | state 20's zero as a block-local `volatile u16 zero = 0` (the stored zero is then the r5 zero reused by the later `unknown_24 = 0`; `*&zero = 0` also works); state 12's loop counter a block-local `row` instead of the function-scope `i`; state 5's flag write as `*root->unknown_45c \|= 1` (the `[0]` form swaps the OR's registers) |
| state 4 swap order | 3 | the bank base read inside the helper before the 0x968 index, the index scaled into its own local (`u32 ia = index * 4`) before the `base + offset + ia` sum |
| state 4 swap temporary | exact | `RA_FORCE` of the slot to r3 and both temporaries to r4 gave exact, so in the original the temporary is allocated after the (global) slot: one caller variable for both arms through a `SWAP_WORDS(offset, a, b, t)` block macro, with the offset in a local so it is not folded into the base |

Tools: scratchpad L52 (q.sh, qd.sh with the L38 diagnostic agbcc that has
RA_FORCE/RL_SKIP plus GR_LOG/LA_*, cd.py per-case diff).

## Lane 51 (2027-01-01)

0x08046A4C (undone, plain C): per-state diff 544 -> 542, SCORE 1142 -> 1140,
12,720 of 12,756 bytes. Rules in patterns.md (lane 51).

- State 48: the context pointer's address taken into a local before the
  IP03_CountUnitSlots call (the original's `ldr r4` before the call): 26 -> 24.
- Reload rotation: an RL_SKIP scan over every reload of the function (diagnostic
  agbcc) finds single one-step shifts worth up to 16 and four together worth 69
  (542 -> 473): after state 86's last reload before state 48 (the original's
  r4 load before the count call is a reload there, one step that the
  candidate lacks), in state 29 and in state 13. Lane 50's state-1 context
  problem is the same mechanism: with state 1 on its own context variable,
  states 48, 49 and 56 improve exactly as with the one-step shift, but state
  1's save-base pseudo takes r6 (the original r5) and the case arms' reloads
  rotate one step early (173).
- State 1's loop: the original re-reads RECORD_ID at the bottom of the loop.
  loop.c hoists it in the candidate because the converted while loop's test
  follows LOOP_VTOP; a do-while after an explicit first test keeps the load
  in the loop but cse then folds the first increment. Not solved.

## Lane 59 (2027-01-01)

0x080AF230 (CoreRegion_000AF230, a particle-pool hit effect step of the
0x080AFF70 family) is exact in plain C (src/engine/080af230.c, 3,392 bytes,
no pad). From lane 56's plain-C starting point at 328 off (frame 124):

| Step | Score | What |
| --- | ---: | --- |
| state 1 Emit zero | 284 | the extra frame slot was cse's known-zero register for Emit's stack argument (PendingCode's result through the `== 0` test, else the countdown merge's zero mask; `LA_GLOBAL` on the mask reproduced the original's `movs #0`): PendingCode's result in `code`, reused for the random height term, and Emit passed the just-stored effect_a/effect_b on its u8 prototype (cse2 folds the read with no zero register left); cooldown through the record; `direction += data_08394579[(s16)countdown]` |
| phase flags | 260 | plain `action->flags` operations, the feedback test as in 0x080AFF70 (gcse's &flags pseudo takes sl) |
| state 3 zeros and Draw | 172 | the countdown increment as a plain member store (its zero mask spans blocks, is left without a register and reload rematerializes the first Draw's zeros); Draw with its definition's prototype, data_08394560 and the scale expressions passed directly |
| spawn loop | 117 / 93 / 50 | two statements per world-x arm (no `x = b; if (c) x = a` rewrite), `step - 32` in one statement, the z product `step * z_direction`, an s16 counter with `if (i != 0)` tests, action->dz/dx read directly in the final Project calls |
| final heights, hit scan | 12 | `height - (s32)(s16)(step - 32)` (fold no longer reassociates it) and the hit scan's position in s16 locals; with the changed insn count gcse's hash order numbers its address pseudos as the original (spill slots) |
| spawn z, state 5 | 6 / 3 / 2 | the actor's z in its own block-local, the else arm added into `sum` (expand_binop puts a target operand first), state 5's clear through `first`/`clear` pointers with signed address compares |
| state 5 zero | exact | the stored zero in a local set between the two addresses (the original's order is that of a counter loop.c eliminated; here the `i * 2` giv is not reduced) |

AdmitParticle (0x080A96B0) is declared with s32 coordinates: the original
caller passes them unextended. Its upstream definition declared s16; it is
byte-identical with s32, which is now its declaration too (local adaptation
of src/unknown/080a96b0.c). Rules in patterns.md (lane 59).

## Lane 63 (2027-01-01)

0x08134B88 (JudgeAction, the three-pass ability rule candidate
selection) is exact in plain C (src/battle/abilities/08134b88.c, 1,616
bytes, no pad). Lane 60's plain-C candidate stood at 26 off, one r8/r9
swap: the row pointer (46 weighted refs over 461 insns, priority 4989) was
allocated before the pass-3 preheader amount copy (7 / 29, 4827).
`-df` shows every row reference; the flags loads of passes 1 and 2 right
after `mov rH, r0` are reload-inherited from r0, so they are the ones that
can leave the row at flow without changing code. Pass 1 now reads the flags
through the returned pointer inside `do { } while (0)` and sets the row to
`first + (action_count & ~0xFF)`: cse sees no copy, combine folds the zero
with nonzero_bits after flow, and the LOOP_BEG note stops regmove's
optimize_reg_copy_1 from moving the read back to the row (which also
updates REG_N_REFS). Row refs 46 -> 44 (4772 < 4827): exact. Controls: the
flags read before a plain `row = first` moves the copy after the load (4
off); `row = first` plus the one-trip loop is canonicalised back by cse
(26); the zero term without the loop is undone by regmove (26); `>> 8`
instead of `& ~0xFF` is not folded by combine (156). With the tree's
prototypes the ability must be u16 throughout (ActionMatchesLaw u16/u8/u8,
InitializeEffect u16/u16/u8, GiveCardForAction u16/u8/s16/u8/u8); a u32
ability gets truncated at each call (101-628 off). ActionMatchesLaw's
definition (0x081343C8) now declares the amount s16 like 0x0813522C's
binding; its bytes are unchanged.
