# Near-miss triage (2026-12-29)

Snapshot of every known original code byte that the completed selection does
not yet build, taken at `bc772f45` (published 93.49% C, 93.68% with original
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
| Candidate is mixed (instruction-bearing inline asm) or register-pinned C: `0x080B5A08`, `0x080AD66C`, `0x080AF230`, `0x080B351C`, `0x080EBB58`, `0x08082AEC`, `0x0806D664`, `0x081023E8`, `0x08134B88`, `0x0807A094`, `0x0807C28C`, `0x080A12FC`, `0x080B3150`, `0x0813B2A8` | 14 | 36,474 | Plain-C rewrite; `0x080EBB58` already matches *with* its asm |
| Pure-C near miss, register allocation only: `0x08001244` (6 instr.), `0x0804DF08` (26) | 2 | 374 | See the per-entry notes |
| Pure-C near miss, structural (insertions, order, size): `0x080198D4`, `0x0801F2EC`, `0x080D241C` (1,036 B uncovered), `0x0807D240` | 4 | 3,354 | |
| Upstream `Parked/` sources and siblings (`0x080014C8`, `0x080016D4`, `0x080018A0`, `0x0806F994`) | 4 | 1,732 | Upstream sources that did not build or match as published |

Seven `undone/` entries (`0x080191B0`, `0x080194A8`, `0x080221E4`,
`0x08039424`, `0x0803AE80`, `0x08040B70`, `0x080A92E4`) were stale: their
ranges are already covered by selected modules. They were removed.

## Distance of the compiling candidates

| Entry | Bytes | Score | Differences (register / stack slot / branch target / opcode / inserted) | Notes |
| --- | ---: | ---: | --- | --- |
| 0x08001244 | 120 | 6 | 6 / 0 / 0 / 0 / 0 | GCSE hash order; matches with the original object's `.LC` numbering (patterns.md) |
| 0x0806F994 | 296 | 2 | 0 / 0 / 0 / 2 / 0 | **matched** (post-store reread through a u8 local) |
| 0x080198D4 | 280 | 4 | 2 / 0 / 0 / 2 / 0 | OR/AND destination at the shared tail |
| 0x0804DF08 | 254 | 26 | 17 / 0 / 0 / 0 / 9 | one-register shift in the loop |
| 0x080B3150 | 540 | 18 | 14 / 0 / 0 / 4 / 0 | candidate pins registers |
| 0x0801F2EC | 332 | 74 | 7 / 0 / 6 / 2 / 59 | 4 bytes short |
| 0x080A12FC | 770 | 314 | 19 / 7 / 10 / 6 / 262 | 38 bytes long |
| 0x080D241C | 1,464 | 199 | 66 / 2 / 54 / 26 / 51 | 4 bytes short |
| 0x0807D240 | 1,706 | 257 | 69 / 0 / 48 / 31 / 109 | 30 bytes short |
| 0x0807A094 | 1,592 | 549 | 34 / 0 / 35 / 11 / 469 | |
| 0x08082AEC | 2,744 | 595 | 260 / 0 / 16 / 29 / 290 | |
| 0x080AD66C | 4,460 | 208 | 95 / 56 / 23 / 4 / 22 | same size; spill-slot order |
| 0x080AF230 | 3,392 | 201 | 75 / 32 / 42 / 9 / 40 | 4 bytes short |
| 0x080B351C | 3,248 | 477 | 93 / 0 / 79 / 73 / 232 | 20 bytes long |
| 0x080EBB58 | 2,944 | 0 | — | exact with recovered bindings, but mixed (instruction-bearing inline asm) |
| 0x08134B88 | 1,616 | 30 | 25 / 4 / 0 / 0 / 0 | 224 asm statements |
| 0x081023E8 | 1,886 | 26 | 2 / 0 / 0 / 0 / 24 | 29 register-pinned locals |
| 0x0806D664 | 2,700 | 136 | 41 / 0 / 22 / 25 / 48 | 44 asm statements |
| 0x0807C28C | 1,372 | 318 | 55 / 0 / 13 / 38 / 212 | 48 bytes short |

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
