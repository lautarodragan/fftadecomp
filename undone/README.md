# WIP tier: C that is not byte-exact yet

`undone/` is the project's work-in-progress tier. It keeps every C candidate
that does not reproduce its original range yet, so that the work is not lost
and whoever continues starts from it. The goal stays byte-exact C for
everything; this tier is temporary by design: **a file leaves it when it
matches** (it is then selected through the normal gates and removed from
here, like every entry before it).

Rules:

* Nothing here is built into the ROM, and WIP C is never counted in an
  official coverage metric. The official number is the exact one
  (data/published-source-progress.json). `tools/wip_status.py` reports a
  second, separate "exact + WIP C" figure as a progress indicator only.
* [index.json](index.json) lists each candidate: `address`,
  `original_bytes`, `source`, the known `blocker`, what was `tried`, the
  `quick_match_args` it needs (symbol supplements, `--link-address`,
  `--trailing`) and optional `alternatives` (other versions worth keeping,
  e.g. a `.nopin.c` with the register pins removed or a `.plain.c`
  rewrite). `no_candidate: true` marks a retained source that is not the
  function at that address.
* Every candidate file starts with a generated `WIP-STATUS` block: range,
  status, score (instructions off), blocker and what was tried. Edit the
  blocker and tried text in index.json and regenerate the block with
  `python3 tools/wip_status.py --rom "$RETAIL_ROM" --write-headers`
  (`--only ADDR` for one entry); the status and score are measured, never
  written by hand.
* Statuses: `exact` (ready to leave the tier through the gates, if plain C),
  `exact_with_asm` (exact only with instruction-bearing asm or register
  pins), `equivalent_not_matching` (same size and only register, stack-slot
  or branch-target differences: structural evidence of equivalence, not a
  behaviour proof), `unverified` (other differences), `does_not_link`,
  `does_not_compile`, `no_candidate`.
* [bindings/](bindings/) holds symbol-only supplements (name = address) that
  some candidates need to link. They were recovered by aligning call targets
  and literal words with the original and are unreviewed diagnostics: review
  each binding's ABI before it is used by a selected module.
* The current table is [docs/wip-status.md](../docs/wip-status.md). Re-run
  the script after changing a candidate: the table shows the previous score
  next to the new one, so progress and regressions are visible.

Entries with status note `snapshot_nonexact` are December 3 reconstruction
snapshot modules that did not reproduce their complete original range in the
integrated build. `snapshot_source` names their path at commit `57ef0579`.
Their ranges stay in the known-code denominator (`verified_code_extensions`
in `data/original-code-catalogue.json`).

A `known_code` field holds the evidence that a candidate's original span is
real code that no catalogue row covers (prologue/epilogue, callers, the
neighbouring functions). Such spans are known code too: they join
`verified_code_extensions`, which is generated from this index by
`python3 tools/integrate_reconstruction_snapshot.py extensions` (no ROM
needed). Re-run it whenever such an entry, or a `snapshot_nonexact` one,
is added or leaves the tier, then `tools/update_source_progress.py`;
tests/test_known_code_extensions.py fails while the catalogue is stale.
The span then stays in the denominator through the exact module that
replaces the entry.

A `NONMATCHING` build mode (WIP C compiled in place of the original bytes)
does not exist yet; most candidates are not proven equivalent, so such an
image would be experimental at best. The official build and the integrated
gate never use this tier.
