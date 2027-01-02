# Register pins and asm barriers: census

<!-- rewritten-note -->
The tables below are the 2026-12-30 census. Since then most of the pinned
sources were rewritten as plain C (patterns.md, "Pinned sources back to plain
C"): 75 modules (35,410 bytes) still carry a pin or an empty barrier.
`python3 tools/source_purity.py --list constrained` lists them, and
`python3 tools/minimize_pins.py --census` recounts their sites into
data/pin-census.json.
<!-- /rewritten-note -->

Generated with `tools/minimize_pins.py` on 2026-12-30, then
updated after `tools/rewrite_pins.py` (below). Per-source counts are
in [data/pin-census.json](../data/pin-census.json); WIP candidates carry
theirs in `undone/index.json` (`scaffolding`).

A *site* is a register pin (`register T x asm("rN")`), an empty asm barrier
(`asm("" : "+r"(x))`, `asm("" : : "r"(x))`) or an empty-asm copy
(`asm("" : "=r"(a) : "0"(b))`). Pins whose variable is an operand of an
instruction-bearing asm statement are not sites: the asm needs them.

## Method

For every selected C source with sites, the tool removed the sites greedily
(all at once, then halves, then single sites, repeated until nothing
changes), keeping each removal under which the module stayed exact with
`tools/quick_match.py` (pinned agbcc `-O2 -mthumb-interwork`, the module's
supplement, link address, defines and trailing alignment). A comment block
directly above a removed site that talks about registers, pins or barriers
went with it. Every rewritten module was re-checked with quick_match, no
rewrite adds an agbcc `-Wuninitialized` warning, and the integrated build of
the whole selection is identical to the retail image.

```sh
python3 tools/minimize_pins.py --rom "$RETAIL_ROM" --module NAME --out new.c --json report.json
python3 tools/minimize_pins.py --rom "$RETAIL_ROM" --undone 0x0806D664 --out new.c
```

## Result (selected sources)

| Measure | Before | After |
| --- | ---: | ---: |
| Selected C sources with sites | 512 | 299 |
| Sites (pins + barriers + copies) | 5,613 | 1,178 |
| Of which register pins | | 705 |
| Sources counted as mixed (pins, constraints or asm statements) | 830 | 642 |

475 selected sources changed; 188 of them (39,664 original bytes) became plain
C. Six sources keep all their sites unmeasured: three are shared by several
modules, two do not build alone in quick_match (an `-O0` module with a data
policy, an excluded `__divsi3`), and 0x08036440's data policy pins the
compiler's assembly text, which any source edit changes.

What remains, by shape:

| Shape | Sites |
| --- | ---: |
| Pin to r0-r3, scratch value (not a call argument or return value) | 457 |
| Barrier, read-write (`"+r"(x)`) | 426 |
| Pin to a callee-saved register (r4-r10, ip) | 189 |
| Barrier, use only (`: : "r"(x)`) | 46 |
| Pin to rN where the value is the N-th argument of a call | 45 |
| Pin to r0-r3 holding a call result / the return value | 14 |
| Empty-asm copy | 1 |

Of the 705 remaining pins, 306 are to r0-r3 and declared without an
initializer (the value is assigned later, usually from a load or an
arithmetic step), and 101 more are r0-r3 copies or arithmetic of locals.
These are block-local temporaries: local-alloc (one basic block) gives
each quantity the lowest free register in priority order, ties going to
the earlier quantity, so a scratch register choice depends on the order
and lifetimes of the other temporaries in the block. That is the shape
where quirk work would pay most: an explanation of local-alloc's quantity
order for these blocks (`tools/regalloc_explain.py` already prints the
quantities, their birth/death and suggestions) would address roughly two
thirds of the remaining pins. The callee-saved pins (189) are global
allocation priorities (`floor_log2(refs) * refs / live_length`; see
patterns.md "Global allocation priority"); 0x080799C0 shows that they can
come from source structure far from the pinned value.

## Source shapes instead of pins (tools/rewrite_pins.py)

After the deletion pass, `tools/rewrite_pins.py` tried, for every remaining
pin to r0-r3 in a single-module source, the source shapes that local-alloc
explains (patterns.md "Local allocation (scratch registers)"): the pin
removed together with its barriers and the pins of related variables, then
inlining, merging, commuting, the local's width and a statement swap, one or
two steps deep, keeping a rewrite only if the module stays exact with no new
agbcc warning, then retrying deletion on the rest.

| Measure | Before | After |
| --- | ---: | ---: |
| Sites (pins + barriers + copies) | 1,178 | 1,075 |
| Register pins | 705 | 617 |
| Of which to r0-r3 (any role) | 516 | 438 |
| Selected sources with sites | 299 | 283 |

73 pins were replaced in 66 modules; 15 more pins and 15 barriers then
went in the deletion pass. What the 73 needed: removal together with the
pins and barriers around them (23), inlining a single-definition local
(22), the local's real width (16), merging two statements (6), a
combination or a swap (6). 209 single-module sources had an r0-r3 pin; the
search found nothing for 143 of them (the naked music-player entries, call-argument and
return-value pins, and scratch pins whose original quantities differ
elsewhere in the block). `tools/regalloc_explain.py` now replays
local-alloc for those ("local-alloc model").

## WIP tier

| Candidate | Score before -> after | Sites removed | Pins / barriers left |
| --- | --- | ---: | --- |
| 0x0806D664 | 136 -> 73 | 27 of 39 | 6 / 6 |
| 0x0807A094 (asm alternative) | 549 -> 542 | 9 of 9 | 0 / 0 |
| 0x0807C28C | 318 -> 318 | 5 of 10 | 2 / 3 |
| 0x08082AEC | 595 -> 595 | 1 of 4 | 0 / 3 |
| 0x080AD66C | 208 -> 156 | 40 of 46 | 3 / 3 |
| 0x080AF230 | 201 -> 170 (now full size) | 168 of 212 | 28 / 16 |
| 0x080B351C | 477 -> 386 | 26 of 34 | 2 / 6 |
| 0x080EBB58 | exact -> exact | 116 of 200 | 39 / 45 |
| 0x081023E8 | 26 -> 26 | 76 of 102 | 18 / 8 |
| 0x08134B88 | 30 -> 30 | 18 of 168 | 57 / 93 |
| 0x0813B2A8 | exact -> exact | 22 of 39 | 11 / 6 |

0x080B5A08 does not link, so nothing was measured. Scores are instructions
off (lower is better); a removal was kept when the score did not get worse,
so several candidates improved.
