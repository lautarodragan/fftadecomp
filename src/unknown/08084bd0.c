/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08084BD0.c
 * Original SHA-256: 6ffaa432b3a3a54ca6c80869bf7aff5d84427ff100e95d3ddb14a74397ce3c8d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

typedef struct {
    u8 unknown_00[8];
    u16 *unknown_08;
    u16 *unknown_0C;
    u8 unknown_10[5];
    u8 unknown_15;
    u8 unknown_16;
    u8 unknown_17;
    s16 unknown_18;
    u16 unknown_1A;
    u16 unknown_1C;
    u8 unknown_1E;
    u8 unknown_1F;
} State08084BD0;

extern u16 CountVisibleListRows(State08084BD0 *state);
extern s32 func_08142950(s32 value, s32 divisor);
extern void func_0814186C(const void *source, void *destination, u32 count);

/* Complete target [0x08084BD0,0x08084C98),200 bytes.
 */
void func_08084BD0(void *unknown, State08084BD0 *state)
{
    u16 *rows = state->unknown_0C;
    u16 tile = (state->unknown_1F << 12) + state->unknown_1C;
    u32 width = state->unknown_15;
    s32 row;
    u16 *cursor;
    u16 frame;
    s32 count;
    u16 line_count;
    u16 *destination;
    u32 transfer_count;

    for (row = state->unknown_17; row != 0; row--) {
        if (width != 0) {
            cursor = rows;
            count = width;
            do {
            *cursor = tile++;
            cursor[state->unknown_15] = tile++;
            cursor++;
            } while (--count != 0);
        }
        rows += state->unknown_15 * 2;
    }

    frame = state->unknown_1A * 2;
    line_count = CountVisibleListRows(state) * 2;
    width = state->unknown_15;
    destination = state->unknown_08;
    count = line_count;
    if (count != 0) {
        transfer_count = width;
        do {
        frame = func_08142950(frame, state->unknown_17 * 2);
        func_0814186C(state->unknown_0C + frame * width,
                     destination, transfer_count & 0x1FFFFF);
        destination += state->unknown_1E;
        count--;
        frame++;
        } while (count != 0);
    }
}
