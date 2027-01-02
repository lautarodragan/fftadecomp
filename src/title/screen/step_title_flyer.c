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

extern u8 *gTitleWork;
extern u16 NextTitleRandom(void *state);
extern s32 InterpolateTitle(s32 start, s32 end, u32 duration, u32 elapsed);
extern s16 Cos(u8 index);
extern s32 Sin(u8 index);
extern void StopFlyerColors(void *component);
extern void *StepTitleAnimation(void *animation);
extern void StepFlyerColors(void *component);
extern void DrawSprite(const void *source, s32 x, s32 y, u32 variant,
                         u32 flip_x, u32 flip_y, u32 flag_28, u32 flag_29,
                         u32 value, u32 mode, u32 transform);

void StepTitleFlyer(State081374DC *state, u8 enabled)
{
    if (!state->stopped) {
        state->timer++;
        state->angle = (u8)state->angle;
        if (state->lifetime) {
            state->lifetime--;
            if ((u16)(state->lifetime % 10U) == 0)
                state->interval += state->speed;
            if (state->lifetime == 0) {
                state->interval = NextTitleRandom(gTitleWork + 0x8998) % 20U + 20;
                state->speed = 1;
                state->lifetime = 5;
            }
        }
        if (state->elapsed) {
            state->elapsed++;
            state->angle = InterpolateTitle((s16)state->start, (s16)state->end,
                                         state->duration, state->elapsed);
            if (state->elapsed >= state->duration)
                state->elapsed = 0;
        } else {
            s32 difference;
            NextTitleRandom(gTitleWork + 0x8998);
            state->start = state->angle;
            if (!state->direction) {
                state->duration = NextTitleRandom(gTitleWork + 0x8998) % 53U + 17;
                state->end = NextTitleRandom(gTitleWork + 0x8998) % 30U + 200;
                state->direction = 1;
            } else {
                state->duration = NextTitleRandom(gTitleWork + 0x8998) % 53U + 10;
                state->end = NextTitleRandom(gTitleWork + 0x8998) % 30U + 32;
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
        state->x += (Cos((u8)state->angle) * (s16)state->interval) >> 7;
        state->y += ((s16)Sin((u8)state->angle) * (s16)state->interval) >> 7;
        state->y += state->offset;
    }
    if ((u16)(((s16)state->x >> 7) - 32) > 176 ||
        ((s16)state->y >> 7) < -32 || ((s16)state->y >> 7) > 192) {
        state->active = 0;
        state->visible = 0;
        if (enabled)
            StopFlyerColors((u8 *)state + 0x1C);
    }
    if (state->visible) {
        const void *image = StepTitleAnimation(state);
        DrawSprite(image, (s16)state->x >> 7, (s16)state->y >> 7,
                       1, 0, 0, 0, 0, -8, 0, state->id - 2);
        if (enabled)
            StepFlyerColors((u8 *)state + 0x1C);
    }
}
