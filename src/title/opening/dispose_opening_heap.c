/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0813C0A8.c
 * Original SHA-256: 8f47e3d5c3aec6aa66311d15070585937f732dadece1e473abbaf5a5812fe2e7
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

extern void *gOpeningHeap;
extern void DisposeHeap(void *owner);

void DisposeOpeningHeap(void)
{
    if (gOpeningHeap) {
        DisposeHeap(gOpeningHeap);
        gOpeningHeap = 0;
    }
}
