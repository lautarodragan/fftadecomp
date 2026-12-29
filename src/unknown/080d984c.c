/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080D984C.c
 * Original SHA-256: bfbb3ae9fb6fd5d932fbf09e72c4a2929f3331b17521c2367a8864323916e6e5
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 unknown_00[0x28];
    u8 first_range[2];
    u8 second_range[2];
} DisplayState;

extern DisplayState *func_08005BFC(void *task);

/* 080D984C..080D987A: 46 bytes. */
void func_080D984C(void *task, u8 selector, u8 start, u8 end)
{
    DisplayState *state = func_08005BFC(task);

    if (selector == 0) {
        state->first_range[0] = start;
        state->first_range[1] = end;
    } else {
        state->second_range[0] = start;
        state->second_range[1] = end;
    }
}
