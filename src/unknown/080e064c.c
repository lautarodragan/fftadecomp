/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080E064C.c
 * Original SHA-256: 0e928fb9ff35f1ba95e3c6e87016be3a5338b3fd4812b7cac00361dd46970577
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

struct InterpolationState {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
};

/* 0x080E064C - 68 bytes.
 * Target: f0b5021c53880221505e002817d090885189411a918008049c4600280cdad788168915880b1cec19251c99190b1c08040028f8db91801480604601385080f0bc01bc0047
 */
void func_080E064C(struct InterpolationState *state)
{
    if (state->remaining != 0) {
        state->error -= state->distance;
        while (state->error < 0) {
            state->current += state->step;
            state->error += state->period;
        }
        state->remaining--;
    }
}
