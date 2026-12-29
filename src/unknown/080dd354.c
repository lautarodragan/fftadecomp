/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080DD354.c
 * Original SHA-256: 9156a07d3df2bc82e902d491e9730cd74a5fd86a10ce473339c81c03766e16f9
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x54];
    u32 unknown_54;
} State080DD354;

/* Complete [0x080DD354, 0x080DD358): 4 bytes, 2 instructions. */
u32 func_080DD354(const State080DD354 *state)
{
    return state->unknown_54;
}
