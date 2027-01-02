#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/080E0A8C.c; SHA256 8fda496e7b64b850c25ba57d671aec3de0d76292fc601295a6bd4157bd4ef9b3; original notices retained. Local adaptation: hex dump removed from a comment. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h"

/* Complete target [0x080E0A8C, 0x080E0C88), 508 bytes, 208 instructions.
 * Incoming R0 is unused; R1 and R2 carry the descriptor and payload.
 */

typedef struct RequestNode {
    u8 status;
    u8 kind;
    u8 unknown_02[2];
    u32 first;
    u32 second;
    u32 control;
    u8 unknown_10[8];
    struct RequestNode *next;
} RequestNode;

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
} Descriptor;

typedef struct {
    void *handle;
    u8 mode;
    u8 unknown_05;
    u16 offset;
    u8 first_alpha;
    u8 second_alpha;
    u16 palette[0x61];
    const u16 *colors;
    LineState first;
    LineState second;
} Payload;

extern u16 gPaletteBuffer[];
extern u8 data_06005800[], data_0600FFA0[];

extern void QueueDmaFill16(RequestNode *entry, u16 first, u32 second, u16 count);
extern void QueueDmaFill32(RequestNode *entry, u32 first, u32 second, u16 count);
extern void SetBackgroundControl(u16 control, u8 layer);
extern void SetBackgroundScrollX(s16 value, u8 layer);
extern void SetBackgroundScrollY(s16 value, u8 layer);
extern u16 GetBackgroundDisplayBit(u8 layer);
extern u16 GetFirstBlendTargetBit2(u8 layer);
extern void SetDisplayMode(u8 value);
extern u32 GetMapBaseBits(u32 packed);
extern u32 GetTileBaseBits(u32 packed);
extern void InitializeLine(LineState *state, s32 x, s32 y, s32 end_x, s32 end_y);
extern void StepLine(LineState *state);
extern u32 IsLineDone(const void *state);
extern void CopyMapPalette(s16 index, void *destination);
extern void ReloadBackdrop(void);
extern void *func_080D3904(void);
extern u8 func_080D39F0(void);
extern void func_080D3A30(void);
extern RequestNode *func_080D3AF8(void);
extern void *FadePaletteToColors(u16 first, u16 count, u16 duration, const u16 *colors);
extern void StopPaletteEffect(void *handle);
extern u32 IsPaletteEffectFinished(void *handle);

u32 func_080E0A8C(void *task, Descriptor *descriptor, Payload *payload)
{
    switch (descriptor->phase) {
    case 0:
        if (func_080D39F0()) {
            payload->colors = func_080D3904();
        } else {
            CopyMapPalette(-1, payload->palette);
            payload->colors = &payload->palette[1];
        }
        payload->mode = descriptor->mode;
        break;
    case 0x100: {
        u16 entry;

        QueueDmaFill32(func_080D3AF8(), -1, (u32)data_0600FFA0, 8);
        /* Map entry: palette 6, tile 0x3FD (the tile filled above).  The ROM
         * loads it into r4 between the two func_080D3AF8 calls (0x080E0AFC)
         * and copies it to r1 after the second (0x080E0B08); 080E0824
         * (0x080E088C, 0x080E0898) and 081104DC (0x08110536, 0x08110542)
         * hold the same 0x63FD the same way. */
        entry = 0x63FD;
        QueueDmaFill16(func_080D3AF8(), entry, (u32)data_06005800, 0x400);
        descriptor->phase++;
        break;
    }
    case 0x101:
        payload->offset = 0;
        payload->first_alpha = 8;
        payload->second_alpha = 8;
        payload->handle = FadePaletteToColors(1, 0x5F, 20, payload->colors);
        if (payload->mode == 1) {
            gPaletteBuffer[0x6F] = payload->offset;
            SetDisplayMode(0);
            SetBackgroundControl(GetMapBaseBits(0x06005800) | GetTileBaseBits(0x06008000) | 3, 2);
            SetBackgroundScrollX(0, 2);
            SetBackgroundScrollY(0, 2);
            gDisplayRegisters.bldcnt_lo = GetFirstBlendTargetBit2(2) | 0x40;
            gDisplayRegisters.bldcnt_hi = 0x20;
            gDisplayRegisters.bldalpha_lo = payload->first_alpha;
            gDisplayRegisters.bldalpha_hi = payload->second_alpha;
            gDisplayRegisters.display |= GetBackgroundDisplayBit(2);
            InitializeLine(&payload->first, payload->first_alpha, 0, 0, 20);
            InitializeLine(&payload->second, payload->second_alpha, 0, 16, 20);
            ReloadBackdrop();
        }
        descriptor->phase++;
        break;
    case 0x102:
        if (payload->mode == 1) {
            StepLine(&payload->first);
            StepLine(&payload->second);
            gDisplayRegisters.bldalpha_lo = payload->first.x;
            gDisplayRegisters.bldalpha_hi = payload->second.x;
            if (!IsLineDone(&payload->first))
                break;
            if (!IsLineDone(&payload->second))
                break;
        }
        if (!IsPaletteEffectFinished(payload->handle))
            break;
        StopPaletteEffect(payload->handle);
        payload->handle = 0;
        if (payload->mode == 1) {
            gDisplayRegisters.bldcnt_lo = 0;
            gDisplayRegisters.display &= ~GetBackgroundDisplayBit(2);
        }
        func_080D3A30();
        descriptor->phase = 2;
        break;
    }
    return 0;
}
