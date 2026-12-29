/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080DD358.c
 * Original SHA-256: 4e5c5b68bc0092ed6e7bb66f5dd47f56b25c4692d807a47ec314c0c7c6e3e17f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x58];
    u32 unknown_58;
} State080DD358;

/* Complete [0x080DD358, 0x080DD35C): 4 bytes, 2 instructions. */
u32 func_080DD358(const State080DD358 *state)
{
    return state->unknown_58;
}
