/* 0x08007AD0 StepHoming */
#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
struct CoordinateStep {
    s32 target_x, target_y;
    s32 current_x, current_y;
    s32 angle, rate, step;
};
extern u32 ArcTan2(s32, s32);
extern s32 DivideSigned(s32, s32);
extern s32 Cos(u8);
extern s32 Sin(u8);

void StepHoming(struct CoordinateStep *state)
{
    s32 turn;

    turn = ((u16)ArcTan2((state->target_x - state->current_x) << 8 >> 16,
                            (state->target_y - state->current_y) << 8 >> 16) >> 8) - state->angle;
    if (turn > 128)
        turn -= 256;
    else if (turn < -128)
        turn += 256;
    turn = DivideSigned(state->rate * turn, 100);
    state->angle += turn;
    if (state->angle < 0)
        state->angle += 256;
    if (state->angle > 255)
        state->angle -= 256;
    state->current_x += state->step * (s16)Cos((u8)state->angle) >> 8;
    state->current_y += state->step * (s16)Sin((u8)state->angle) >> 8;
}
