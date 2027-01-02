/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/081378EC.c
 * Original SHA-256: d4d1ce55788a90e53ad97d50d77c88f2e34cefcaa5db51e9840d64f0bccb1843
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    void *resource;
    u8 enabled;
} ResourceState;

extern u32 IsPaletteEffect(void *resource);
extern void StopPaletteEffect(void *resource);

void StopFlyerColors(ResourceState *state)
{
    state->enabled = 0;
    if (IsPaletteEffect(state->resource))
        StopPaletteEffect(state->resource);
}
