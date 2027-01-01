# Fork plan: finishing the US decompilation

Scope: the `lautarodragan/fftadecomp` fork, working directly on `main`. Upstream's
claim-issue / 24-hour / per-function-PR process is not used here; a single
consolidated PR upstream may be offered at the end. Every technical rule in
[AGENTS.md](../AGENTS.md) and the [skill](../.agents/skills/ffta-decomp/SKILL.md)
still applies: pinned agbcc `-O2 -mthumb-interwork`, whole-range proof, one
integrated image with a verified final hash, no ROM bytes or extracted content
in Git.

Measured on 2026-12-29 at `1dc3951` with the private US ROM
(SHA-256 `43fc8204…dc19`, SHA-1 `4ac05441…83d9`).

## 1. Where we stand

### Reproduced baseline

`tools/bootstrap.py` + `tools/build_completed.py --jobs 4` on a fresh 4-core
container: 4,146 modules compiled, zero cache hits, 624,304 compiled bytes,
`whole_image_identical: true`, final file SHA-256 `43fc8204…dc19`, 112 s.

### Coverage, deduplicated by original ROM range

| Set | Modules | Bytes |
| --- | ---: | ---: |
| Published build (`config/completed-build.json`) | 4,146 | 624,304 |
| December 3 snapshot (`reconstruction/source-index.json`) | 5,475 | 1,200,268 |
| of which pure C / mixed | 5,371 / 104 | 1,139,330 / 60,938 |
| Snapshot ranges reproduced exactly by the probe (below) | 5,347 | 1,143,800 |

The snapshot is a strict superset of the published build: every published
range is inside it, and it adds 575,964 bytes.

Denominators:

* Published denominator: 1,299,456 code bytes (historical catalogue 1,203,130
  plus 96,326 bytes of verified source outside it). 624,304 of them = 48.0%.
* The snapshot adds 60,792 more verified code bytes outside that denominator,
  so the known-code denominator is now **1,360,248 bytes**.
* Snapshot coverage: 1,200,268 / 1,360,248 = **88.2%**. With only what the
  probe reproduces today: 1,143,800 = 84.1%. The published build is 45.9% of
  the enlarged denominator.

### What is left

| Remaining | Ranges | Bytes |
| --- | ---: | ---: |
| Known code not covered by any accepted module | 91 | 159,980 |
| of which covered by an `undone/` candidate | – | 116,796 |
| of which has no source at all | 42 | 43,184 |
| Snapshot modules the probe cannot reproduce yet | 128 | 56,468 |

* `undone/` holds 61 unmatched C candidates, 132,046 bytes in total (9,922 of
  them overlap ranges that are already accepted, so their boundaries need
  rechecking). They are large: the median is 1,168 B, the mean 2,165 B, and the largest are
  13,080 B (`0x0803197C`), 12,756 B (`0x08046A4C`), 8,790 B (`0x080B8414`) and
  8,740 B (`0x080B5A08`). `undone/index.json` also lists 5 ranges with no
  retained source (`0x08003F10` 2,992 B, `0x080000FC` 344 B, …).
* The 43,184 bytes with no source are dominated by one block:
  `0x08A39920`, 31,800 B. Its catalogue rows (`*Body` names) are code
  relocated to IWRAM at run time, with mode `unknown`. The other 41 ranges total
  11,384 B: startup and IRQ ARM code at `0x080000C0`, the OAM sprite appenders
  around `0x080014C8`–`0x08001B00`, text-stream processors at `0x0801510E` and
  `0x080154D8`, and the library mixer at `0x08144510`/`0x08144B2C`.
* In `data/functions.csv` (5,185 rows): 5,034 rows are covered,
  9 are partly covered, and 142 are not covered (72 of them have an `undone/`
  candidate). 13,254 uncovered bytes are not in the catalogue at all.
* Not yet classified: 25,712 bytes below the first resource (`0x0814942C`) are
  in neither the code catalogue nor `data/resource-addresses.csv`. Across the
  ROM, 74,584 bytes that are neither 0x00 nor 0xFF are unclassified. Some of
  this is rodata, and some may be code that was never catalogued.
* Mixed modules (104 / 60,938 B, about 1.1 KB of inline instructions in the
  published subset) count as recovered, but converting them to pure C is a
  later polish step.

### Why the snapshot is not in the build yet

`reconstruction/` ships sources, headers, interface stubs and per-module symbol
maps, but no build manifest. Its sources were refactored (they use
`func_XXXXXXXX`/`data_XXXXXXXX`/named externs and `reconstruction/include`), so
the existing manifest entries do not link against them as they are.
`tools/probe_reconstruction_snapshot.py` (removed after Phase 0; `git show 57ef0579:tools/probe_reconstruction_snapshot.py`)
derives a manifest entry for every module (it reuses the published entry where
the offset and size match, and otherwise uses the pinned profile). It binds
every unresolved symbol with non-emitting `.set`/`.thumb_set` supplements, then
compares each module's full range with retail. It writes no ROM.

Results (`--jobs 4`, about 7 minutes):

| Probe status | Modules | Bytes |
| --- | ---: | ---: |
| exact | 5,015 | 1,013,200 |
| exact with 1 to 3 trailing alignment bytes (`trailing_alignment_bytes`) | 332 | 130,600 |
| unresolved symbols (`memcpy`, `gClearMemory`, `__make_fp`, `__make_dp`, …) | 67 | 44,400 |
| compile error (mostly header/include paths, e.g. libgcc wrappers) | 42 | 8,384 |
| link error | 14 | 2,810 |
| mismatch (1 to 8 differing bytes, mostly literal-pool symbol values) | 5 | 874 |

## 1a. Phase 0 result (2026-12-29)

Phase 0 is done. The snapshot was promoted (`reconstruction/src` -> `src/`,
`reconstruction/include` -> `include/`, per-module bindings regenerated as
`asm/interfaces/<address>.s`) by
[`tools/integrate_reconstruction_snapshot.py`](../tools/integrate_reconstruction_snapshot.py),
which replaces the probe (`git show 57ef0579:tools/probe_reconstruction_snapshot.py`).

| Integrated build (`build_completed.py --jobs 2`, 4-core box shared with 2 agents) | |
| --- | ---: |
| Modules / compiled bytes | 5,441 / 1,190,522 |
| Coverage of 1,360,248 known code bytes | 87.52% |
| Pure C / mixed | 5,344 (1,133,136 B) / 97 (57,386 B, 2,266 inline B) |
| Build time, zero cache hits | 231 s |
| Final image | `whole_image_identical: true`, SHA-256 `43fc8204...dc19`, `cmp` identical |

What changed versus the probe's derivation:

* Bindings come first from the module's own snapshot supplement/map named in
  `source-index.json` (the probe only looked at `<address>.s`), then the
  published supplement, the shared `asm/external_thumb_symbols.s`, other
  snapshot maps (only names with one address everywhere) and
  `reconstruction/symbols.json`. No binding was guessed from a `func_/data_`
  name, and none points inside its own module. Of the probe's 128 failures,
  96 are now exact (unresolved symbols 57/67, compile errors 24/42, link errors
  12/14, mismatches 3/5: those were wrong literal-pool symbol values); 2
  modules the probe passed fail the source-mix rule (inline asm > 10%).
* Unchanged published spans keep their module name (393 snapshot renames
  reverted to the published identity); `functions` lists come from the
  published entry when they still link, otherwise from the ELF symbols.
* The 96 `gg` contributions keep their published source (the snapshot had
  replaced 95 of them with shubshub imports of the same spans); 2 other
  published sources are kept because their snapshot version has a symbol no
  map defines. 5 superseded snapshot files were removed.
* Multi-function sources with `#error Select ...` get the `-D` of the branch
  that defines the module's entry; 2 snapshot "mixed" modules whose only asm is
  register variables or asm labels are pure C; `include/ffta.h` now redirects to
  the in-tree attributed copy of shubshub's `ffta.h` (same body).
* Mixed accounting is measured from the compiled listing. Documented
  `assembly_ratio_exception`s were added for 39 tiny modules (1,398 B): 11 BIOS
  SWI wrappers (`system_kernel`), 5 libgcc lib1funcs routines (`_call_via_r0`,
  `__divsi3`, `__modsi3`, `__udivsi3`, `__umodsi3`; `low_level_engine`) and 23
  sound-driver handlers with a private call ABI (`audio`). **Owner decision:**
  if these should not count, drop them to `undone/` (1,398 B, 0.1%).

Left in `undone/` (status `snapshot_nonexact`, 34 modules / 9,746 B, all in
lanes E/F):

| Reason | Modules | Bytes |
| --- | ---: | ---: |
| `agb_flash` SDK wrappers need `vendor/sa2-sdk` headers + per-function selection | 18 | 2,330 |
| libgcc `fp-bit` wrappers need the old agbcc variant + `L_*` selection | 6 | 2,258 |
| `.rodata` emitted outside the span (constants defined locally; shubshub imports) | 4 | 3,818 |
| Inline asm > 10% (`080D3024` 27%, `08135D38` 37%, `0813B2A8` 12%, `081448C4` 45%) | 4 | 1,030 |
| Nonexact (`080A84E8`: 2 extra bytes, 8 differ; `08131E90`: 3 differ) | 2 | 514 |

Their ranges stay in the denominator via `verified_code_extensions` in
`data/original-code-catalogue.json` (consumed by `update_source_progress.py`;
generated from undone/index.json by `integrate_reconstruction_snapshot.py
extensions`, which also takes the entries with a `known_code` field).

Open items for the lanes: 229 binding names are module-local views bound to
different addresses in different modules (`gOpeningSequence`, `root`,
`gChildEntry`, ...); they link correctly per module but should be renamed to
unique or `data_XXXXXXXX` names when a lane touches those files. The 61
pre-existing `undone/` candidates were not rechecked against the new selection
(9.9 KB of them overlapped accepted ranges before Phase 0).

## 1b. Lane F toolchain decisions (2026-12-29)

* **Library compiler profiles.** Library objects are built the way their
  vendors built them, as pret/pokeemerald does: the four `agb_flash` objects
  at `-O1` (normal agbcc), libgcc's `dp-bit.o`/`fp-bit.o` and the m4a
  `m4a.o` with `old_agbcc -O2` (same pinned agbcc tree, `make old`; built by
  `tools/bootstrap.py`, selected per module with `"compiler": "old_agbcc"`).
  Each profile was established from a whole public source file matching in
  source order, not by trying flags per function; game code stays on
  `agbcc -O2`. See the skill topic "Library objects and their original
  toolchain".
* **Game objects compiled at `-O0`** (lanes A/D, 2026-12-29). Two game
  objects were built without optimisation: `[0x08000254, 0x080007C8)` (the
  main loop and its startup/VBlank helpers, 11 functions) and
  `[0x08003A08, 0x08003A6C)` (2 functions). Evidence, per object and not per
  function: every function in the range sets up the `-O0` frame pointer
  (`push {r7, lr}`, then `r7 = sp`, locals and arguments spilled to
  `[r7]`), and every statement reloads its globals from the literal pool
  with no common-subexpression, register-allocation or branch optimisation;
  no `-O2` function in the ROM uses r7 as a frame pointer. The neighbouring
  objects (`0x080007C8` onward, `0x08003A6C` onward) are ordinary `-O2`.
  These modules declare `"compiler_flags": ["-O0", "-mthumb-interwork"]`
  with the pinned normal agbcc (8 of them were already built that way
  through `build_rom.py`'s implicit default, now explicit). `-O0`, like
  `-O1`, leaves dead `.LCn` pointer words in `.rodata`; they use the reviewed
  `agbcc-unreferenced-pointer-objects-v1` policy. No other function is
  compiled at `-O0`; a function is moved to this profile only together with
  the rest of its object and only on this prologue evidence.
* **Whole-object modules.** `AgbFlash*` (4 modules), `LibgccDpBit`,
  `LibgccFpBit` and `M4aSoundDriverC` each cover one original object file and
  replace the per-function imports that covered parts of them.
* **SA2 SDK sources.** SAT-R/sa2 (393357f) has no license file, so it is not
  pinned as a submodule (a multi-hundred-MB game repository) or vendored. The
  needed SDK bodies and the GBA register subset are adapted into
  `src/libraries/{flash,m4a}` and `include/libraries/{flash,m4a}` with
  attribution and "no license grant inferred", like the shubshub imports.
* **Original library assembly** (owner decision, 2026-12-29). Routines that
  were hand-written assembly in the original SDK or library object are
  selected as `kind: "assembly"` modules. Rules:
  - only objects documented as assembly in the original library, with a public
    reference source named in the module's `original_assembly` evidence
    (`library`, `reference_repository`, `reference_revision`,
    `reference_path`, `routines`), adapted with attribution like the C imports;
  - source under `src/**.s`; `.incbin` and byte/halfword/string/fill data
    directives are rejected, `.include` may only name an attributed
    definitions file under `include/**.inc` (`tools/build_rom.py`
    `validate_original_assembly`, `tests/test_original_assembly.py`);
  - built, linked and compared like every other module, but counted as its own
    category: `data/published-source-progress.json` reports
    `original_assembly_bytes` separately and `published_original_bytes` /
    `percent` count C and mixed modules only.
  First modules: the m4a_1.s routines `SoundMain`/`SoundMainRAM`
  (`0x08144510`, 948 B, FFTA's older mono mixer), `MPlayMain`/`TrackStop`
  (`0x08144B2C`, 684 B) and `ply_note` (`0x08144E08`, 512 B), adapted from
  pret/pokeruby `src/libs/m4a_1.s`. The other m4a_1.s handlers stay the mixed
  C modules already selected.

## 1c. Start-up code and lane G (2026-12-29)

* **crt0.s** (`0x080000C0`-`0x08000254`, 404 B) is selected as original
  assembly (`Crt0`, `src/platform/startup/crt0.s`): the AGB SDK start-up
  and its two-path `intr_main` variant (game-specific priority order),
  referenced to pret/pokeruby `src/crt0.s`. `AgbMain` is the Thumb routine at
  `0x08000254` (lane A, still an `undone/` candidate).
* **Lane G is not a 31.8 KB code block.** The IWRAM code is the 3,648-byte
  block that `func_0808F74C` copies with CpuSet from `0x08A38ADC` to
  `0x03005F28` (run address = ROM address - 0x08A38ADC + 0x03005F28, recorded
  as `runtime_address`). It is Thumb code compiled like the game code and
  linked at its ROM address; the selected functions match byte for byte there
  (calls inside the block are PC-relative, so they hold at either address; data
  inside the block is addressed by its IWRAM address through supplements), so
  no overlay section is needed for them. Everything after it,
  `0x08A39920`-`0x08A41B10`, is 0xFF erased-flash fill: no pointer or call
  refers to it, and its catalogue ranges (31,800 + 928 + 352 B) are removed
  from the known-code denominator (`excluded_non_code_ranges` in
  `data/original-code-catalogue.json`).
* Lane G code is complete: `0x08A39458` (`EmitSpriteEntries`, 672 B, the OAM
  writer behind `0x08A397D8`) is plain C written with the types of
  shubshub's matched sibling `0x08A3915C`. The same types made
  `0x08A38FC8` plain C, and the pinned `0x08A397D8`, `0x08A39774`,
  `0x08A39884` and `0x08A398B8` were replaced by their exact upstream
  files: no lane G module uses `register asm` pins or asm barriers.

## 1d. Register-pin cleanup in lane F (2026-12-29)

Of the 128 lane F modules that needed `register asm` pins or empty asm
barriers, 118 have a file at the same address in shubshub `ee15e505`, and all
118 compile exactly (34,654 B), after pinning include paths, adding two
upstream headers (`history_unit.h`, `positioned_equipment.h`) to
`pin-ee15e505`, excluding duplicate external names, binding five `g_object_*`
and one `g_table_*` name, and replacing two array initializers by their ROM
constants. They replace the local sources in place (same paths), are credited
in `data/upstream-imports.*`, and contain no `asm` statements. Ten pinned lane
F modules (6,330 B) have no upstream file yet.

## 2. Plan

### Phase 0: integrate the snapshot (one agent, serial, first) - done, see 1a

Goal: `config/completed-build.json` + `src/completed-index.json` describe all
5,475 snapshot modules. `build_completed.py` then produces the retail hash with
about 1.2 MB compiled.

1. Turn the probe's derived entries into real manifest entries. Promote the
   snapshot sources into `src/<subsystem>/` following
   [source-layout](source-layout.md), merge `reconstruction/include` into
   `include/` (185 shared headers differ and 46 header paths exist only in the snapshot, so keep both variants
   working or make the published sources build against the snapshot headers),
   and commit generated symbol bindings as `asm/interfaces/<address>.s` (only
   `.global/.set/.thumb_set`).
2. Fix the 128 probe failures by category: missing libc/libgcc symbols, include
   paths, wrong Thumb bits. Anything that stays nonexact moves to `undone/` and
   leaves the selection; none falls back to reference bytes.
3. Refresh `data/completed-function-hashes.csv`, `completed-build-validation.json`
   and `published-source-progress.json` (new denominator 1,360,248), then run
   `tests/` and one integrated build with its final hash.

Expected: 1 to 2 agent-days, mostly mechanical. Do it before parallel work
starts, because every later batch rebases on the new manifest.

### Phase 1 onward: parallel lanes

Lanes are fixed address ranges. A lane owns every remaining item in its range
(`undone/` candidates, no-source ranges, Phase 0 leftovers, boundary
discovery). Two agents never touch the same original range. Per-lane totals
(bytes still to recover):

| Lane | Range | Undone | No source | Phase 0 leftovers | Total |
| --- | --- | ---: | ---: | ---: | ---: |
| A | `08000000`–`08020000` | 6 / 2,352 | 25 / 7,476 | 17 / 3,334 | 13,162 |
| B | `08020000`–`08060000` | 8 / 33,274 | – | 14 / 6,964 | 40,238 |
| C | `08060000`–`08098000` | 10 / 24,886 | – | 16 / 16,410 | 41,296 |
| D | `08098000`–`080A8000` | 5 / 14,946 | – | 6 / 2,352 | 17,298 |
| E | `080A8000`–`080C0000` | 10 / 35,102 | – | 4 / 1,002 | 36,104 |
| F | `080C0000`–`08A00000` (incl. libraries) | 21 / 21,186 | 13 / 1,956 | 67 / 25,336 | 48,478 |
| G | `08A00000`– (IWRAM-relocated block) | 1 / 300 | 4 / 33,752 | 4 / 1,070 | 35,122 |

(Undone totals are whole candidate sizes, including the 9.9 KB that overlaps
accepted ranges.) Lanes A+D and the leftover-heavy part of F can be merged when
fewer agents are available. Lane G first needs boundary and mode work (ARM or
Thumb, runtime base, relocation source/destination like the two existing
`relocation_*_base` entries). Treat it as its own project.

A separate, read-only **discovery lane** classifies the 25,712 unclassified
bytes in the code area and the other unclassified spans. Each one becomes a
resource span, a new catalogue code range (handed to the lane that owns its
address), or confirmed padding.

### Per-batch workflow (every lane)

1. **Pick** the next item in your lane from `undone/index.json`, the no-source
   list or the Phase 0 leftover list. Establish the whole original boundary,
   mode and ABI ([boundary-and-abi](../.agents/skills/ffta-decomp/references/boundary-and-abi.md)).
   Start from the `undone/` candidate when there is one.
2. **Decompile** with the pinned agbcc `-O2 -mthumb-interwork` only. One
   evidence-backed hypothesis per edit. Use `tools/find_matching_rule.py`,
   `check_matching_rewrites.py` and `diagnose_module_build.py` for diagnosis,
   and record the failed hypotheses.
3. **Verify the full range locally** with `tools/build_function.py` /
   `compare_module_build.py`: every byte of the span, including literals and
   alignment.
4. **Register an increment**: one selection per batch in
   `data/source-build-selections.json`, with disjoint ranges and module names.
   `tools/build_source_hashes.py` checks it without a ROM. A batch is 5 to 20
   functions or about 4 to 16 KB, whichever comes first.
5. **Integrate**: a single integrator (one agent, or a lock: whoever pushes to
   `main`) folds pending selections into `completed-build.json`, runs
   `build_completed.py` once, checks `whole_image_identical` and the final
   file hash, and pushes. Lanes rebase on `main` before registering.
6. Record any new reusable matching rule in the existing skill topic, with
   preconditions and a counterexample.

Conflict avoidance: lanes own address ranges, so source files never collide.
The shared files are `config/completed-build.json`, `src/completed-index.json`,
the hash CSV and the progress JSON. Only the integrator edits them. Lanes add
only to `data/source-build-selections.json`, which merges cleanly when each lane
appends its own selection object. Shared headers in `include/` may be extended,
but not changed incompatibly, without the integrator.

### Throughput and limits

* An integrated build takes about 2 minutes now and about 4 minutes after
  Phase 0 (the probe compiles 5,475 modules in about 7 minutes including
  retries). Integrate a few times a day, not per function.
* The remaining code is the hard tail. The 61 candidates average about 2.2 KB
  and are the ones earlier campaigns left nonexact; 16 catalogue rows inside them are
  `frozen_nonexact` or `bounded_blocked` in `data/functions.csv`. Plan for
  0.5 to 3 KB of exact code per agent-day on this tail. With 5 to 7 lanes,
  about 190 KB (Phase 1+ total) is several weeks of agent time, not days. The
  first 50% of each lane (small and medium items) will go much faster than
  the multi-KB state machines.
* Limits: agbcc does not run in parallel inside one module. The build caps
  `--jobs` at 4, so a 4-core box supports about 4 lanes compiling at once. The
  ROM stays private, so every agent needs its own copy outside the checkout.
  A function that cannot be matched with the pinned profile stays in
  `undone/`: no flag search and no raw bytes.
* Done means: every catalogued code range, plus every newly discovered one, is
  in the selection; `build_completed.py` compiles all code; the final hash
  matches. Then, optionally, convert mixed modules to pure C and offer one
  consolidated upstream PR.

## 3. Reproduce these numbers

```sh
python3 tools/bootstrap.py
python3 tools/build_completed.py --input "$ROM" --output "$OUT/rebuilt.gba" \
  --report "$OUT/build-report.json" --jobs 4
```

The Phase 0 integration itself ran from `57ef0579` (it reads the snapshot tree
removed afterwards):

```sh
python3 tools/integrate_reconstruction_snapshot.py promote
python3 tools/integrate_reconstruction_snapshot.py integrate --input "$ROM" \
  --work-dir "$OUT/int" --report "$OUT/integration.json" --jobs 2
python3 tools/build_completed.py --input "$ROM" --output "$OUT/rebuilt.gba" \
  --report "$OUT/build-report.json" --jobs 2
python3 tools/integrate_reconstruction_snapshot.py metadata --input "$ROM" \
  --build-report "$OUT/build-report.json" --verified-date 2026-12-29 --cmp-passed
python3 tools/update_source_progress.py
```

The range arithmetic (union of `data/original-code-catalogue.json`,
`src/completed-index.json` and `reconstruction/source-index.json`, minus
`undone/index.json`) needs no ROM.
