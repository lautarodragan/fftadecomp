/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080EAB34.c
 * Original SHA-256: 547258e4de70b18910dfbd9b3beb71a32b4dca8ef6e64899d776b831aee13fca
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x080EAB34 - 172 bytes
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct ScrollDescriptor {
    u16 phase;
} ScrollDescriptor;

typedef struct ScrollState {
    u16 counter;
    u16 unknown_02;
    s32 x;
    s32 y;
    u8 angle;
    u8 unknown_0D;
    u16 angle_step;
    void *child;
} ScrollState;

void func_080D7220(const void *record, u8 bank, u8 layer,
                   s16 x, s16 y, u16 flags);
void *func_080D3E9C(const void *record, void *parent);
void *func_080D3F08(void *child);
s32 Sin(u8 angle);
void SetBackgroundScrollX(s16 coordinate, u8 layer);
void SetBackgroundScrollY(s16 coordinate, u8 layer);

u32 func_080EAB34(void *task, void *descriptor, void *payload)
{
    ScrollDescriptor *control = descriptor;
    ScrollState *state = payload;
    s16 wave_offset;
    s16 x;
    s16 y;

    switch (control->phase) {
    case 0:
        func_080D7220((const void *)0x088F4D48, 1, 3, 0, 0, 0);
        state->child = func_080D3E9C((const void *)0x0894D6E8, task);
        state->angle_step = 2;
        break;
    case 1:
        break;
    case 0x100:
        state->child = func_080D3F08(state->child);
        state->counter++;
        wave_offset = (s16)Sin(state->angle) >> 4;
        state->angle += state->angle_step;
        state->x -= 332;
        state->y -= 166;
        x = state->x >> 8;
        y = state->y >> 8;
        SetBackgroundScrollX(x - wave_offset, 3);
        SetBackgroundScrollY(y, 3);
        break;
    }
    return 0;
}
