/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/08042E48.c
 * Original SHA-256: 5e97131f706c1089f2f7f7f2d1a33a6f45663de713fcef7515e36d3083e69d63
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/interfaces/08001fec_bindings.h"

/* Complete 0x08042E48..0x08042EB8, 112 bytes, 51 instructions.
 */
typedef struct {
    u8 unknown_00[8];
    u16 *destination;
    u16 *source;
    u8 unknown_10[5];
    u8 width;
    u8 value;
    u8 columns;
    s16 limit;
    u8 unknown_1A[4];
    u8 stride;
} CopyState;

/* Conditional ordinary ABI views from complete root and helper entries. */
extern u16 CountVisibleListRows(CopyState *state);
extern s32 func_08142950(s32 dividend, s32 divisor);
extern void func_0814186C(const void *source, void *destination, u32 control);

void func_08042E48(CopyState *state, u16 index)
{
    u16 rows = CountVisibleListRows(state) * 2;
    s32 width = state->width;
    u16 *destination = state->destination;
    s32 count = rows;

    while (count) {
        index = func_08142950(index, state->columns * 2);
        func_0814186C(state->source + index * width,
            destination, ((u32)(width * 2) >> 1) & 0x001FFFFF);
        destination += state->stride;
        count--;
        index++;
    }
}
