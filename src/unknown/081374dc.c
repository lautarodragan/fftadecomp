/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/081374DC.c
 * Original SHA-256: d370d313cd59741b3122e7744c491aa29f90cd4b457ac328a11dd1bf4bb6370f
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Target [0x081374DC, 0x08137774), 664 bytes.
 */
typedef struct {
    u8 unknown_00[0x68];
    u8 stopped;
    u8 unknown_69;
    u16 angle;
    u16 start;
    u16 end;
    u8 direction;
    u8 elapsed;
    u8 duration;
    u8 active;
    u8 visible;
    u8 unknown_75;
    u8 id;
    u8 unknown_77;
    u16 timer;
    u16 lifetime;
    u16 interval;
    u16 speed;
    u16 offset;
    u16 x;
    u16 y;
} State081374DC;

extern u8 *data_0200F3B0;
extern u16 func_08137A80(void *state);
extern s32 func_081369B0(s32 start, s32 end, u32 duration, u32 elapsed);
extern s16 func_08007A60(u8 index);
extern s32 func_08007A4C(u8 index);
extern void func_081378EC(void *component);
extern void *func_08136028(void *animation);
extern void func_0813785C(void *component);
extern void func_08001F34(const void *source, s32 x, s32 y, u32 variant,
                         u32 flip_x, u32 flip_y, u32 flag_28, u32 flag_29,
                         u32 value, u32 mode, u32 transform);

void func_081374DC(State081374DC *state, u8 enabled)
{
    if (!state->stopped) {
        state->timer++;
        state->angle = (u8)state->angle;
        if (state->lifetime) {
            state->lifetime--;
            if ((u16)(state->lifetime % 10U) == 0)
                state->interval += state->speed;
            if (state->lifetime == 0) {
                state->interval = func_08137A80(data_0200F3B0 + 0x8998) % 20U + 20;
                state->speed = 1;
                state->lifetime = 5;
            }
        }
        if (state->elapsed) {
            state->elapsed++;
            state->angle = func_081369B0((s16)state->start, (s16)state->end,
                                         state->duration, state->elapsed);
            if (state->elapsed >= state->duration)
                state->elapsed = 0;
        } else {
            s32 difference;
            func_08137A80(data_0200F3B0 + 0x8998);
            state->start = state->angle;
            if (!state->direction) {
                state->duration = func_08137A80(data_0200F3B0 + 0x8998) % 53U + 17;
                state->end = func_08137A80(data_0200F3B0 + 0x8998) % 30U + 200;
                state->direction = 1;
            } else {
                state->duration = func_08137A80(data_0200F3B0 + 0x8998) % 53U + 10;
                state->end = func_08137A80(data_0200F3B0 + 0x8998) % 30U + 32;
                state->direction = 0;
            }
            difference = state->end - state->start;
            if (difference < 0)
                difference = -difference;
            if (difference > 127) {
                if (state->end > state->start)
                    state->start += state->end;
                else
                    state->start -= 256;
            }
            state->elapsed = 1;
        }
        state->x += (func_08007A60((u8)state->angle) * (s16)state->interval) >> 7;
        state->y += ((s16)func_08007A4C((u8)state->angle) * (s16)state->interval) >> 7;
        state->y += state->offset;
    }
    if ((u16)(((s16)state->x >> 7) - 32) > 176 ||
        ((s16)state->y >> 7) < -32 || ((s16)state->y >> 7) > 192) {
        state->active = 0;
        state->visible = 0;
        if (enabled)
            func_081378EC((u8 *)state + 0x1C);
    }
    if (state->visible) {
        const void *image = func_08136028(state);
        func_08001F34(image, (s16)state->x >> 7, (s16)state->y >> 7,
                       1, 0, 0, 0, 0, -8, 0, state->id - 2);
        if (enabled)
            func_0813785C((u8 *)state + 0x1C);
    }
}
