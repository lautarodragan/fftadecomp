/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0813EB64.c
 * Original SHA-256: 1cfa0cbf04b81c4cb00c759f0fc0da6fe9aaa10ecc6b5a3c3eae959fdfef0df0
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"

typedef struct {
    u8 mode;
    u8 unknown_01;
    u16 elapsed;
    u16 duration;
    u8 first;
    u8 last;
} BrightnessTransition;

/* The interpolation at 0x0813EB7A repeats func_081369B0. */
static inline s16 interpolate(s16 first, s16 last, u16 duration, u16 elapsed)
{
    if (elapsed >= duration)
        return last;
    first += (last - first) * elapsed / duration;
    return first;
}

/* Complete target: [0x0813EB64, 0x0813EBB2), 78 bytes. */
void func_0813EB64(BrightnessTransition *state)
{
    switch (state->mode) {
    case 0:
        break;
    case 1:
        g_control_flags_03000940.bldy_lo = interpolate(state->first, state->last,
                                                      state->duration, state->elapsed);
        if (state->duration <= state->elapsed)
            state->mode = 0;
        else
            state->elapsed++;
        break;
    }
}
