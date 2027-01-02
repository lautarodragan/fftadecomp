/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0813EF38.c
 * Original SHA-256: 0c1bd61fdac596d4207672be7a62b2cc2c805edb8f4cacb574383e970f276f38
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_00[0x10];
    u16 position[4];
} PositionState;

extern void CpuSet(const void *, void *, u32);

void SetSnowRegion(PositionState *state, const u16 *position)
{
    CpuSet(position, state->position, 4);
}
