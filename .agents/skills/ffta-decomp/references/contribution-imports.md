# Verify contributions and imports

Read for external source submissions and upstream adoption. A reported match,
README percentage or an archive containing C does not prove reproducible recovery.

## Inventory before counting

List every file, C definition, exported entry, claimed original span, header,
symbol supplement and verification script. Multiple C variants for one original
entry are implementations of one function, not additional recovered functions.
Distinguish an existing nonexact C from missing C and an already exact selection
from new work. Check current source/index and original-range overlap.

Normalize archive separators safely, including backslash paths and Unicode names.
Reject absolute/traversal paths and escaping symlinks; inspect nested directories
before concluding source is absent. Do not publish submitted text tables or
extracted assets just because they arrived beside permitted original C.

## Reproduce from the actual files

Bind the contribution to a Git commit or archive digest, exact source/dependency
hashes and license notices. Verify that all claimed sources and verifier scripts
exist. Missing paths, undocumented compiler flavors or stale source/report hashes
leave a claim unverified. A wrapper hash is not automatically a child-report pin.

Compile unchanged submitted source under this repository's pinned profile first.
Record every variant's generated extent and complete original-range equality.
Do not summarize several variants as though only their unique entry count was
the number of files examined. Keep any later adaptation separate from the
unchanged baseline, with its own source-bound proof.

Check direct/indirect bindings, Thumb mode and data objects. An explicit
non-emitting symbol supplement may describe verified addresses where supported;
it must not contain instructions, includes or raw bytes. Do not graft a different
project's types, compiler assumptions or entire SDK into FFTA by analogy.

## Adoption and attribution

Adopt only source that passes local complete-range validation and the normal
coherent integration build. Nonexact source can inform a diagnosis but must not
be published as whole exact. Preserve upstream licensing and source notices;
original documentation licensing does not relicense imported code.

Upstream files often quote their target as a hex dump in a comment. Remove the dump
(keep the range, size and explanation), add `Local adaptation: hex dump removed from
a comment.` to the provenance comment and set `local_adaptation` to
`comment_dump_removed` in the ledger entry; `tests/test_no_hex_dumps.py` fails on the
original form.

Record provenance in both source headers and the existing import metadata:
upstream repository, immutable commit, original path/symbol, target entry/span,
source hash, local adaptation, license and validation result. Update
`data/upstream-imports.json` / CSV according to the existing schema. Deduplicate
original ranges, and report attributed imports separately from independent work.
Do not inflate progress by counting variant files, repeated gates or overlap.
Modules with origin `upstream_import_with_local_adaptation` (pinned include
paths, an initializer read from its ROM constant) keep their provenance in the
manifest's `upstream_*` fields and the source header;
`tools/refresh_release_metadata.py` regenerates their ledger entries from the
manifest, and `tests/test_upstream_imports.py` fails if one is missing. Until
2026-12-29 these 120 modules (76,994 B) were not credited in the ledger totals.
An object module that compiles several original functions as one translation
unit (needed when the original object's shared state, e.g. its constant-label
counter, affects code generation; `Object_08000EC8`) lists each imported
function in `upstream_functions` (name, offset, size, upstream_*); the ledger
gets one entry per function with a `module` field, so merging never drops
credit.

### Re-check the upstream head, including parked files

The pinned import commits go stale. Before reconstructing an uncovered or mixed
range, list the upstream head's `src/` and `Parked/` for that address and
compile the file as it is (pin its headers under
`include/abi/upstream/shubshub/pin-<commit8>/`). Case, 2026-12-29 at shubshub
`ee15e505`: in lane F alone this gave 17 uncovered functions and 16 pure-C
replacements for mixed modules, byte-exact after at most an initializer fix;
five more `Parked/` files were byte-identical (parked for upstream's own proof
tooling, which this repository does not use) or one volatile qualifier away.
Counterexample: a parked file can be parked because it really does not match
(0x080FD6E8 was 12 bytes short until its pair bytes were made volatile), so
each file still needs the full local and integrated proof. Local `.rodata` from
array initializers must be replaced first (patterns: "Library objects and
their original toolchain").

Sweep of every lane at `ee15e505` (2026-12-29): 71 more files were exact, 57
uncovered (27,270 bytes incl. `0x0803197C`, 13,080 B, and `0x08069658`,
7,120 B, whose local `undone/` rewrites were far off) and 14 pure-C
replacements for mixed modules. Three recurring adjustments, none a source
change: a function the external symbol table already names needs
`external_exclude_symbols` (otherwise the link fails with a duplicate
definition); a 2-, 6- or 14-byte function followed by alignment needs
`trailing_alignment_bytes: 2`; and where a mixed module's only purpose for its
inline assembly was the trailing `.hword 0` pad (ROM pads with zero, agbcc
with `mov r8, r8`), the pure-C module ends at the last instruction with
`trailing_alignment_bytes: 2` instead, giving up 2 covered padding bytes.
Counterexample: files that compile to a frame-pointer prologue
(`push {r7, lr}; mov r7, sp`, e.g. `0x080004B0`, `0x0800058C`) belong to a
different build profile and do not match at `-O2`; they are not near misses.

Re-check pinned modules too, not only uncovered and mixed ones. On
2026-12-29, 118 of lane F's 128 kind-c modules with `register asm` pins or
empty asm barriers had an upstream `ee15e505` file at the same address, and
every one was exact without any `asm`; besides the usual adjustments they
needed two more upstream headers in `pin-ee15e505`, `.set` bindings for
upstream's `g_object_<address>`/`g_table_<address>` names, and two array
initializers replaced by their ROM constants. An imported file compiled
unchanged keeps origin `upstream_import`, which the ledger refresh does not
regenerate: add its `data/upstream-imports.*` entry and the index row's
`upstream_*` fields by hand (`tests/test_upstream_imports.py` checks both).

## Deliver a reviewable change

Submit source, required headers/bindings, selection/index updates and compact
hash/results through a PR. Keep ROMs, original extracted ASM, dialogue/text packs,
private paths, credentials and raw local reports out of it. The contribution
claim/24-hour activity policy is in `CONTRIBUTING.md`; this technical skill does
not replace that policy. Include failed/unsupported claims and their limits in
the review summary without presenting them as recovered bytes.
