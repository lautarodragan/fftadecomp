/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080100E0.c
 * Original SHA-256: 190044321989796c28649f994587a54be7607cb8688b6ce1216f787bf8d16c4f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[6];
    u16 flags;
} RenderState;

extern RenderState *func_0800C614(void *object);

/* Complete [0x080100E0, 0x0801010C): 44 bytes, 18 instructions. */
void func_080100E0(void *object, u8 enabled)
{
    RenderState *state = func_0800C614(object);

    if (enabled)
        state->flags |= 2;
    else
        state->flags &= 0xFFFD;
}
