/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0801057C.c
 * Original SHA-256: 51cff91c316b3239482c70baecb21084589e0c3f5a5804f64f0f6656c1bde188
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_000[6];
    u16 flags;
    u8 unknown_008[0x284];
    u16 field_28C;
} RenderState;

extern RenderState *func_0800C614(void *object);

/* Complete [0x0801057C, 0x0801059C): 32 bytes, 13 instructions. */
void func_0801057C(void *object)
{
    RenderState *state = func_0800C614(object);

    state->field_28C = 0;
    state->flags &= 0x7FFF;
}
