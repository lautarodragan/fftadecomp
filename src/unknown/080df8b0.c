/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080DF8B0.c
 * Original SHA-256: 5b97f69072f710787acba5885a110ddb064a26c749c9acd6476dc66c6f10630d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x30];
    u32 flags;
} ObjectState;

extern ObjectState *func_080DD350(void *object);

u8 func_080DF8B0(void *object)
{
    ObjectState *state = func_080DD350(object);

    if (state->flags & 0x20)
        return 1;
    return 0;
}
