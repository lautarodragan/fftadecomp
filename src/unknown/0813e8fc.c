/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813E8FC.c
 * Original SHA-256: ade098349e6903031385e3492d6a855ea839d9bf554613780cc2bb57e1ce8527
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Target [0x0813E8FC, 0x0813E9F2), 246 bytes.
 */
typedef struct {
    u8 active;
    u8 unknown_01;
    s16 x;
    s16 y;
    u8 unknown_06[2];
    s32 fixed_x;
    s32 fixed_y;
    u8 unknown_10[4];
    u16 amplitude;
    s16 velocity;
    u8 direction;
    u8 unknown_19;
    u16 duration;
    u16 elapsed;
    u16 period;
    u8 updated;
} State0813E8FC;

typedef struct {
    u8 unknown_00[2];
    s16 y;
    u8 unknown_04[2];
    s16 height;
} Bounds0813E8FC;

extern s32 func_081426B8(s32 numerator, s32 denominator);
extern s16 func_08007A60(u8 index);

void func_0813E8FC(State0813E8FC *state, const Bounds0813E8FC *bounds)
{
    state->fixed_y += state->velocity;
    if (state->duration) {
        if (state->direction) {
            if (state->elapsed < (state->period >> 1)) {
                state->fixed_x += (state->amplitude * func_08007A60(func_081426B8(
                    state->elapsed << 6, state->period >> 1))) >> 8;
            } else {
                state->fixed_x -= (state->amplitude * func_08007A60(func_081426B8(
                    (state->period - state->elapsed) << 6, state->period / 2))) >> 8;
            }
        } else {
            if (state->elapsed < (state->period >> 1)) {
                state->fixed_x -= (state->amplitude * func_08007A60(func_081426B8(
                    state->elapsed << 6, state->period >> 1))) >> 8;
            } else {
                state->fixed_x += (state->amplitude * func_08007A60(func_081426B8(
                    (state->period - state->elapsed) << 6, state->period / 2))) >> 8;
            }
        }
        if (++state->elapsed > state->duration) {
            state->direction = state->direction != 1;
            state->elapsed = 0;
        }
    }
    state->x = state->fixed_x >> 8;
    state->y = state->fixed_y >> 8;
    state->updated = 1;
    if (state->y > bounds->y + bounds->height)
        state->active = 0;
}
