#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/080E0824.c; SHA256 b5c6f3b0a0081a893d0ccf8fafb9aed05c56352a71e3d4caeeaed99a47e8aa36; original notices retained. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h"

// Complete target [0x080E0824, 0x080E0A8C), 616 bytes.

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
    u16 phase;
    u8 unknown_02[6];
    u32 mode;
} Command080E0824;

typedef struct {
    void *effect;
    u8 mode;
    u8 unknown_05;
    u16 color;
    u8 first;
    u8 second;
    u8 unknown_0A[2];
    u16 *palette;
    LineState first_line;
    LineState second_line;
} State080E0824;

typedef struct RequestNode RequestNode;

extern u16 gPaletteBuffer[];
extern u16 data_03003862[];
extern u8 data_06005800[];
extern u8 data_06008000[];
extern u8 data_0600FFA0[];

extern u16 *func_080D3904(void);
extern RequestNode *func_080D3AF8(void);
extern void CpuSet(const void *source, void *destination, u32 control);
extern void QueueDmaFill32(RequestNode *entry, u32 first, u32 second, u16 count);
extern void QueueDmaFill16(RequestNode *entry, u16 first, u32 second, u16 count);
extern void *FadePaletteToMix(u16 first_color, u16 mask, u8 speed,
                           u16 value, u8 first, u8 second);
extern void SetDisplayMode(u8 value);
extern u32 GetMapBaseBits(u32 packed);
extern u32 GetTileBaseBits(u32 packed);
extern void SetBackgroundControl(u16 control, u8 layer);
extern void SetBackgroundScrollX(s16 offset, u8 layer);
extern void SetBackgroundScrollY(s16 offset, u8 layer);
extern u16 GetFirstBlendTargetBit2(u8 index);
extern u16 GetBackgroundDisplayBit(u8 index);
extern void InitializeLine(LineState *state, s32 x, s32 y, s32 endX, s32 endY);
extern void StepLine(LineState *state);
extern u32 IsLineDone(const void *state);
extern u32 IsPaletteEffectFinished(void *effect);
extern void StopPaletteEffect(void *effect);
extern void GetBackdropRange(u16 *count, s16 *x, s16 *y, u16 **source);
extern void SetBackdropRange(u16 count, s16 x, s16 y, u16 *palette);
extern u16 MixColors(u16 color, u16 reference, u8 amount, u8 mode);
extern void ScrollBackdrop(void);
extern void func_080D3A14(void);

u32 func_080E0824(void *task, Command080E0824 *command, State080E0824 *state)
{
    switch (command->phase) {
    case 0: {
        u16 *buffer = func_080D3904();

        state->mode = command->mode;
        CpuSet(data_03003862, buffer, 0x5F);
        state->palette = buffer + 0x60;
        break;
    }
    case 0x100: {
        u16 entry;

        QueueDmaFill32(func_080D3AF8(), -1, (u32)data_0600FFA0, 8);
        /* Map entry: palette 6, tile 0x3FD (the tile filled above).  As in
         * merged src/080E0A8C.c, the ROM loads it into r4 between the two
         * func_080D3AF8 calls (0x080E088C) and copies it to r1 after the
         * second (0x080E0898). */
        entry = 0x63FD;
        QueueDmaFill16(func_080D3AF8(), entry, (u32)data_06005800, 0x400);
        command->phase++;
        break;
    }
    case 0x101:
        state->color = 0;
        state->first = 8;
        state->second = 8;
        state->effect = FadePaletteToMix(1, 0x5F, 0x14, state->color, 8, 8);
        if (state->mode == 1) {
            gPaletteBuffer[0x6F] = state->color;
            SetDisplayMode(0);
            SetBackgroundControl(GetMapBaseBits((u32)data_06005800) |
                          GetTileBaseBits((u32)data_06008000) | 3, 2);
            SetBackgroundScrollX(0, 2);
            SetBackgroundScrollY(0, 2);
            gDisplayRegisters.bldcnt_lo = 0x40 | GetFirstBlendTargetBit2(2);
            gDisplayRegisters.bldcnt_hi = 0x20;
            gDisplayRegisters.bldalpha_lo = 0;
            gDisplayRegisters.bldalpha_hi = 0x10;
            gDisplayRegisters.display |= GetBackgroundDisplayBit(2);
            InitializeLine(&state->first_line, 0, 0, state->first, 0x14);
            InitializeLine(&state->second_line, 0x10, 0, state->second, 0x14);
        }
        command->phase++;
        break;
    case 0x102:
        if (state->mode == 1) {
            StepLine(&state->first_line);
            StepLine(&state->second_line);
            gDisplayRegisters.bldalpha_lo = state->first_line.x;
            gDisplayRegisters.bldalpha_hi = state->second_line.x;
            if (!IsLineDone(&state->first_line))
                break;
            if (!IsLineDone(&state->second_line))
                break;
        }
        if (!IsPaletteEffectFinished(state->effect))
            break;
        StopPaletteEffect(state->effect);
        state->effect = 0;
        if (state->mode == 1) {
            u16 count;
            s16 x;
            s16 y;
            u16 *source;
            u16 i;

            GetBackdropRange(&count, &x, &y, &source);
            CpuSet(source, state->palette, count);
            for (i = 0; i < count; i++)
                state->palette[i] = MixColors(state->palette[i],
                    state->color, state->first, state->second);
            SetBackdropRange(count, x, y, state->palette);
            ScrollBackdrop();
            gDisplayRegisters.bldcnt_lo = 0;
            gDisplayRegisters.display &= ~GetBackgroundDisplayBit(2);
        }
        func_080D3A14();
        command->phase = 2;
        break;
    }
    return 0;
}
