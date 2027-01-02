/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08011188.c
 * Original SHA-256: e776c61a5d8bec746ba8aaf581dd577b9c6dc52dd3856743cbf7bb9fa15d5bad
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

struct State08011188 {
    u8 unknown_00[0x14];
    u16 flags;
};

/* Complete [0x08011188, 0x08011196): 14 bytes, 7 instructions. */
void RemoveSpriteWhenFinished(struct State08011188 *state)
{
    state->flags |= 0x200;
}
