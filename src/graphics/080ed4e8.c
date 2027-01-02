/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080ED4E8.c
 * Original SHA-256: aa13c2f5a15e2b317b226d8b9490ae7e7eb95eb2ef6a0b5e0b0ba3c8bd5e3d74
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"
#include "abi/upstream/shubshub/control_flags.h"

// 0x080ED4E8..0x080ED7AE: 710 bytes, 355 instructions plus literal pools.

typedef struct {
    u16 step;
    u16 unknown_02;
    u16 *samples;
} Command080ED4E8;

typedef struct LineState {
    s32 x;
    s32 y;
    s32 endX;
    s32 endY;
    s32 stepX;
    s32 stepY;
    s32 deltaX;
    s32 deltaY;
    s32 accumulator;
    s32 error;
    s32 remaining;
} LineState;

typedef struct {
    u8 active;
    u8 unknown_01;
    u16 timer;
    s16 base;
    s16 offsets[160];
    u8 phase_a;
    u8 phase_b;
    u16 phase_c;
    u8 unknown_14A[2];
    u16 *samples;
    LineState fade;
    LineState first;
    LineState second;
    void *scanline_task;
    void *window;
    void *effect;
    void *closing;
} Wave080ED4E8;

/* data_08149CE8 holds &gDisplayRegisters.bg0hofs .. .bg3vofs. */
typedef struct {
    u16 *registers[8];
} ScrollRegisters;

extern const ScrollRegisters data_08149CE8;
extern const u8 data_083993AC[];
extern const u8 data_083993B4[];
extern void *func_080D9914(u8 first, u8 second, void *parent);
extern void func_080D9BA8(void *task, u8 value);
extern void *func_080D9A24(u8 first, u8 second, u8 count, const void *entries, void *parent);
extern void GetMapBackgrounds(u8 *first, u8 *second);
extern u16 GetFirstBlendTargetBit2(u8 layer);
extern u16 GetBackgroundDisplayBit(u8 layer);
extern void InitializeLine(LineState *state, s32 x, s32 y, s32 endX, s32 endY);
extern void StepLine(LineState *state);
extern u32 IsLineDone(const void *state);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);
extern void func_080D9B38(void *);
extern void func_080ED308(Wave080ED4E8 *);
extern void func_080ED3B8(Wave080ED4E8 *);

static inline void set_blend_targets(void)
{
    u8 first;
    u8 second;

    GetMapBackgrounds(&first, &second);
    gDisplayRegisters.bldcnt_lo = 0x40 | GetFirstBlendTargetBit2(2);
    gDisplayRegisters.bldcnt_hi =
        GetFirstBlendTargetBit2(first) | GetFirstBlendTargetBit2(second) | 0x30;
}

u32 func_080ED4E8(void *owner, Command080ED4E8 *command, Wave080ED4E8 *wave)
{
    ScrollRegisters registers;
    u16 offset;
    u16 i;
    u16 line;
    void *task;
    void *window;

    switch (command->step) {
    case 0:
        registers = data_08149CE8;
        wave->base = *registers.registers[4];
        task = func_080D9914(2, 0, owner);
        func_080D9BA8(task, 1);
        wave->scanline_task = task;
        window = func_080D9A24(0, 16, 0, 0, owner);
        set_blend_targets();
        gDisplayRegisters.bldalpha_lo = 0;
        gDisplayRegisters.bldalpha_hi = 16;
        wave->window = window;
        InitializeLine(&wave->fade, 160, 0, -31, 30);
        wave->active = 1;
        offset = 0;
        for (i = 0; i < 160; i++) {
            wave->offsets[i] = offset;
            if (i & 1)
                offset--;
        }
        wave->samples = command->samples;
        wave->effect = func_080DFD8C(data_083993AC, 1, 4, 0, owner);
        break;
    case 1:
        break;
    case 0x100:
        StepLine(&wave->fade);
        func_080ED308(wave);
        if (IsLineDone(&wave->fade)) {
            wave->timer = 210;
            func_080D9B38(wave->window);
            command->step++;
        }
        break;
    case 0x101:
        gDisplayRegisters.bldalpha_lo = 16;
        gDisplayRegisters.bldalpha_hi = 16;
        command->step++;
        break;
    case 0x102:
        if (--wave->timer == 0) {
            wave->timer = 10;
            InitializeLine(&wave->first, 16, 0, 0, 15);
            InitializeLine(&wave->second, 16, 0, 16, 15);
            wave->closing = func_080DFD8C(data_083993B4, 3, 4, 0, owner);
            command->step++;
        }
        break;
    case 0x103:
        for (line = 0; line < 160; line++)
            wave->offsets[line] += 4;
        if (wave->timer == 0 || --wave->timer == 0) {
            StepLine(&wave->first);
            StepLine(&wave->second);
        }
        gDisplayRegisters.bldalpha_lo = wave->first.x;
        gDisplayRegisters.bldalpha_hi = wave->second.x;
        if (IsLineDone(&wave->first)) {
            gDisplayRegisters.display &= ~GetBackgroundDisplayBit(2);
            command->step++;
        }
        break;
    case 0x104:
        wave->active = 0;
        func_080D9B38(wave->scanline_task);
        command->step = 2;
        break;
    }
    if (wave->active)
        func_080ED3B8(wave);
    return 0;
}
