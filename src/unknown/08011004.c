/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08011004.c
 * Original SHA-256: 8deb0783a27ae67bd805d554849f3e0366904ffd6364a3f936e4d5b8a37aedc4
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 status;
    u8 unknown_01[0x0D];
    u16 field_0e;
    u16 field_10;
} State08011004;

/* Complete [0x08011004, 0x08011010): 12 bytes, 6 instructions. */
void func_08011004(State08011004 *state)
{
    state->field_0e = 0;
    state->field_10 = 0;
    state->status = 1;
}
