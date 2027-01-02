/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/08085558.c
 * Original SHA-256: 6c01fc226454c349ad17c348a2c0c9a5cb2c00f0991a2e261e13738c12af9f17
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_00[8];
    u16 *unknown_08;
    u16 *unknown_0C;
    u8 unknown_10[5];
    u8 unknown_15;
    u8 unknown_16;
    u8 unknown_17;
    s16 unknown_18;
    u8 unknown_1A[4];
    u8 unknown_1E;
} State08085558;

extern u16 CountVisibleListRows(State08085558 *state);
extern s32 func_08142950(s32 first, s32 second);
extern void func_0814186C(const void *source, void *destination, u32 count);

/* Complete target [0x08085558, 0x080855C8), 112 bytes.
 */
void func_08085558(State08085558 *state, u16 index)
{
    u16 rows = CountVisibleListRows(state) * 2;
    int width = state->unknown_15;
    u16 *destination = state->unknown_08;
    u32 remaining = rows;

    while (remaining != 0) {
        index = (u16)func_08142950(index, state->unknown_17 * 2);
        func_0814186C(state->unknown_0C + width * index,
                      destination, ((u32)(width * sizeof(u16)) >> 1) & 0x001FFFFF);
        destination += state->unknown_1E;
        remaining--;
        index++;
    }
}
