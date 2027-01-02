/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0813C0D8.c
 * Original SHA-256: a15babcce526c8ba100541a9de04445366242a4dd51726d732879071ffb0252f
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

extern void *gOpeningHeap;
extern void FreeMemory(void *owner, u8 *object);

void FreeOpeningMemory(u8 *object)
{
    FreeMemory(gOpeningHeap, object);
}
