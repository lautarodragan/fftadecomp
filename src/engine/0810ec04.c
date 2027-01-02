// Target: complete [0x0810EC04, 0x0810EF0C), 776 bytes, including literal pools.
//
// Task callback: builds a 192-line backdrop gradient, fades OBJ palette 7
// toward 0x65C9, slides two sprites in and scrolls the gradient up the
// screen, then waits for the status byte the descriptor points at to reach
// 2 and scrolls it the rest of the way.

#include "abi/upstream/shubshub/headers-abf21d825bd8-a36df498/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit a36df49823c136dff16ff4dca748caa6d83a113d; src/0810EC04.c; SHA256 725609805ce2be135fff6c2ac92c26535f57552f77a09212227f3374270f87bd; original notices retained. Local adaptation: hex dump removed from a comment. */
#include "abi/upstream/shubshub/headers-abf21d825bd8-a36df498/control_flags.h"

typedef struct {
    u16 phase;
    u8 unknown_02[2];
    u8 *status;
} Descriptor;

typedef struct {
    s16 current;
    s16 remaining;
    s16 error;
    s16 step;
    s16 period;
    s16 distance;
} InterpolationState;

typedef struct {
    u16 counter;
    u8 unknown_02[2];
    u8 *status;
    void *script_task;
    void *upper;
    void *lower;
    InterpolationState upper_motion;
    InterpolationState lower_motion;
    u16 gradient[0xC0];
    u16 backdrop[0xA0];
    InterpolationState scroll;
} Payload;

extern u16 gSpritePalette[][16];
extern const u8 data_08504BE4[];
extern const u8 data_0894D690[];

extern void func_080E0608(InterpolationState *, s16, s16, s16);
extern void func_080E064C(InterpolationState *);
extern u8 func_080E0690(InterpolationState *);
extern void CpuSet(const void *, void *, u32);
extern void DarkenColors(const u16 *, u16 *, u16, u8);
extern void MixColorArray(const u16 *, u16 *, u16, u16, u8, u8);
extern void *func_080D5CC0(const void *, u16, s16, s16, s16, u8, u8, u8);
extern void SetSpriteOrder(void *, s16);
extern void SetSpriteFlipX(void *, u8);
extern void SetSpriteObjectMode(void *, u8);
extern void *func_080D3E9C(const void *, void *);
extern void func_080D3F84(void *, u8, u8);
extern void *func_080D3F08(void *);
extern void RemoveSprite(void *);
/* Signed coordinates, as most callers declare it: the ROM passes the ldrsh
 * value unextended.  The merged definition's u16 view is 280 bytes off. */
extern void func_080107D4(void *, s16, s16, u8);
extern void SetBackdropColors(const u16 *);
extern u16 GetBackgroundDisplayBit(u8);

u32 func_0810EC04(void *task, Descriptor *descriptor, Payload *payload)
{
    switch (descriptor->phase) {
    case 0: {
        InterpolationState red, green, blue;
        u16 i;
        u16 count = 0xC0;   /* a variable: the literal is 2 bytes off */

        payload->status = descriptor->status;
        func_080E0608(&red, 0, 9, count);
        func_080E0608(&green, 0, 14, count);
        func_080E0608(&blue, 0, 25, count);
        for (i = 0; i < count; i++) {
            func_080E064C(&red);
            func_080E064C(&green);
            func_080E064C(&blue);
            payload->gradient[i] = red.current | (green.current << 5) | (blue.current << 10);
        }
        {
            /* CpuFill16: one halfword source for all 160 transfers.  The ROM
             * loads 0x65C9 into r1 and copies it to r0 for the store
             * (0x0810ECD8-0x0810ECDE). */
            volatile u16 fill = 0x65C9;
            CpuSet((const void *)&fill, payload->backdrop, 0x010000A0);
        }
        *payload->status = 0;
        break;
    }
    case 1:
        break;
    case 0x100:
        DarkenColors(gSpritePalette[7], gSpritePalette[9], 16, 8);
        MixColorArray(gSpritePalette[7], gSpritePalette[7], 16, 0x65C9, 16, 14);
        payload->upper = func_080D5CC0(data_08504BE4, 0, 0x78, 0, 0x32C, 7, 1, 0);
        payload->lower = func_080D5CC0(data_08504BE4, 0, 0x80, 0, 0x32C, 9, 1, 0);
        SetSpriteOrder(payload->upper, -1);
        SetSpriteFlipX(payload->lower, 1);
        SetSpriteObjectMode(payload->lower, 1);
        payload->script_task = func_080D3E9C(data_0894D690, task);
        func_080D3F84(payload->script_task, 0, 0xFF);
        func_080E0608(&payload->upper_motion, 0, 0x120, 0x6C);
        func_080E0608(&payload->lower_motion, 0, 0x120, 0x8A);
        func_080E0608(&payload->scroll, 0xC0, 0x20, 0x50);
        SetBackdropColors(payload->backdrop);
        descriptor->phase++;
        break;
    case 0x101: {
        u8 done = 1;

        if (!func_080E0690(&payload->upper_motion)) {
            func_080E064C(&payload->upper_motion);
            func_080107D4(payload->upper, 0x78, payload->upper_motion.current, 0);
            done = 0;
        }
        if (!func_080E0690(&payload->lower_motion)) {
            func_080E064C(&payload->lower_motion);
            func_080107D4(payload->lower, 0x78, payload->lower_motion.current, 0);
            done = 0;
        }
        if (payload->counter == 0)
            gDisplayRegisters.display &= ~GetBackgroundDisplayBit(3);
        if (++payload->counter > 0x27) {
            func_080E064C(&payload->scroll);
            SetBackdropColors(&payload->gradient[payload->scroll.current]);
            if (func_080E0690(&payload->scroll) && done)
                descriptor->phase++;
        }
        break;
    }
    case 0x102:
        payload->script_task = func_080D3F08(payload->script_task);
        if (payload->script_task)
            break;
        RemoveSprite(payload->upper);
        payload->upper = 0;
        RemoveSprite(payload->lower);
        payload->lower = 0;
        *payload->status = 1;
        descriptor->phase++;
        break;
    case 0x103:
        if (*payload->status == 2) {
            func_080E0608(&payload->scroll, 0x20, 0, 0x38);
            descriptor->phase++;
        }
        break;
    case 0x104:
        func_080E064C(&payload->scroll);
        SetBackdropColors(&payload->gradient[payload->scroll.current]);
        if (func_080E0690(&payload->scroll))
            descriptor->phase++;
        break;
    case 0x105:
        descriptor->phase = 2;
        break;
    }
    return 0;
}
