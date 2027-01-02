/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08137AD0.c
 * Original SHA-256: a0533638720a46fe1f3119572d155b37c0a6289c161b3933033378ebafe41f97
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

extern void *gTitleHeap;
extern void DisposeHeap(void *owner);

void DisposeTitleHeap(void)
{
    if (gTitleHeap != 0) {
        DisposeHeap(gTitleHeap);
        gTitleHeap = 0;
    }
}
