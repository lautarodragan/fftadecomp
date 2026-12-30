# Remaining coverage (what is neither exact C nor WIP C)

Measured 2026-12-30 at 0d6829f6 from `data/published-source-progress.json`,
`src/completed-index.json`, `data/original-code-catalogue.json` and
`undone/index.json`. The known-code denominator is the union of the
catalogue ranges, its verified extensions and every built module span
(`tools/update_source_progress.py`).

| Measure | Bytes |
| --- | ---: |
| Known original code (denominator) | 1,351,398 |
| Built and byte-exact (all kinds) | 1,278,304 |
| of which original assembly modules (not counted as recovered C) | 2,548 |
| **Official (exact C)** | 1,275,756 (94.403%) |
| Not built at all | 73,094 |
| WIP C inside the denominator (compiles and links) | 22,592 (44,030 after the lost-header update below) |
| **Neither exact C nor WIP C** | **53,050** (31,612 after the lost-header update below) |

`wip_status.py`'s "Exact + WIP C" row adds 23,512 WIP bytes; 920 of them are
outside the denominator (0x0800E268, 492 B, is not in the catalogue; the
catalogue row for 0x080D241C stops at 0x080D2828, so 428 of its 1,464 bytes
are not counted). The difference between 52,130 (75,642 − 23,512) and
53,050 is that overcount.

## Breakdown by kind

| Kind | Bytes | Items | C feasible? |
| --- | ---: | --- | --- |
| Lost-header C (`does_not_compile`: the December 7 headers are gone) | 30,228 → 8,790 | 0x080B8414 (8,790) left; 0x08046A4C, 0x080A23B8 and 0x0809B88C compile again (see below) | 0x080B8414 has no real candidate: the retained file is only a wrapper around a body that exists nowhere; fresh reconstruction needed. |
| No real candidate (retained file is another function) | 11,224 | 0x0808D624 (6,224: a 13-state task step), 0x080A5B98 (5,000: retained source is a 24-byte trampoline) | Yes: fresh reconstruction from the disassembly. |
| Pinned / inline-asm draft that does not link | 8,740 | 0x080B5A08 (12 pins; five callees unbound) | Yes: needs bindings, then a plain-C rewrite. |
| Original library assembly, built and verified | 2,548 | crt0 (404), m4a SoundMain (948), MPlayMain (684), ply_note (512) | No: hand-written SDK assembly (the m4a routines are ARM/Thumb asm in the SDK itself). Already exact; reported in its own category. |
| ARM-mode routine with no undone entry | 252 | 0x080050C8 (ARM, after 0x08005088) | Not with Thumb agbcc; would need ARM-mode agbcc evidence (`-marm`) or stays original assembly. Its neighbour 0x08005088 (64, ARM) is listed as WIP but has the same blocker. |
| Alignment halfwords inside catalogued envelopes | 58 | 29 × `0000` pads (e.g. 0x08002ECA, 0x080D241A, 0x08148B5E) | Bookkeeping only: the preceding module does not claim its trailing pad. Claimable by extending a module's span when the next one is 4-aligned. |

Outside the denominator altogether (not catalogued, so neither counted nor
missing): the debug monitor's ARM program at 0x08FE2000 (lane 18's gap walk),
the 492 bytes of 0x0800E268 and the 428-byte tail of 0x080D241C.

No catalogued range is data mis-catalogued as code any more (the 0xFF fill
after the IWRAM block was excluded on 2026-12-29), and no function is kept
as original assembly without either a module or an undone entry except
0x080050C8 above.

## Lost-header update (2026-12-30, lane 21)

The context of three of the four drafts was recreated and they compile and
link again (scores in docs/wip-status.md): 0x08046A4C (12,756 B; callee
prototypes in `include/items/interfaces/08046a4c_bindings.h`, its asm entry
replaced by a plain uninitialised local), 0x080A23B8 (5,056 B; needed only
`ffta/types.h`) and 0x0809B88C (3,626 B; `include/abi/interfaces/0809b88c_bindings.h`).
That moves 21,438 bytes into the WIP tier. 0x080B8414 is reclassified as
`no_candidate` (8,790 B): its retained source is a wrapper only.

## Note on the official number

The official count includes 67 `kind: mixed` modules (35,454 B); 64 of them
(35,362 B) contain instruction-bearing inline asm (the rest only register
pins or empty barriers). Under the current "plain C only" rule for new
selections these were grandfathered in; rewriting them in plain C does not
change the number but is the remaining quality debt.
