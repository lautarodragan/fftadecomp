# Unmatched candidates

The [address and source index](index.json) lists archived C attempts and ranges without retained C. Candidate status applies to that source version. These files are outside the completed selection and contribute zero completed bytes.

Entries with status `snapshot_nonexact` are December 3 reconstruction snapshot
modules that did not reproduce their complete original range in the integrated
build. `snapshot_source` names their path at commit `278238bc`; restore the file
there before building it, because relative includes assume that location. Each
`note` gives the measured reason. Their ranges stay in the known-code denominator
(`verified_code_extensions` in `data/original-code-catalogue.json`).
