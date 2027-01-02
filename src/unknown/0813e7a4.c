/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813E7A4.c
 * Original SHA-256: 4f6bcac4ba0bf182a72ffe664c4d7961ccf274a38b22807f1a6ba9118f88971e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Target [0x0813E7A4, 0x0813E8FA), 342 bytes.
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
} State0813E7A4;

typedef struct {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
} Bounds0813E7A4;

extern s32 func_081426B8(s32 numerator, s32 denominator);
extern s16 func_08007A60(u8 index);
extern u32 func_08002804(void);
extern s32 func_08142950(s32 value, s32 divisor);

void func_0813E7A4(State0813E7A4 *state, const Bounds0813E7A4 *bounds,
                   u16 delta_x, u16 delta_y)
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
        if (++state->elapsed > state->period) {
            u32 random;
            u16 half_duration;
            state->direction = state->direction != 1;
            random = func_08002804();
            half_duration = state->duration >> 1;
            state->period = half_duration +
                (func_08142950((s16)random, state->duration) >> 1);
            state->elapsed = 0;
        }
    }
    state->fixed_x += (s16)delta_x << 8;
    state->fixed_y += (s16)delta_y << 8;
    state->x = state->fixed_x >> 8;
    state->y = state->fixed_y >> 8;
    if (state->y <= bounds->y + bounds->height) {
        if (state->x < bounds->x || state->x > bounds->x + bounds->width) {
            state->updated = 0;
        } else {
            state->updated = 1;
        }
    } else {
        state->active = 0;
    }
}
