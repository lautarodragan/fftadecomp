/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/081102F4.c
 * Original SHA-256: b2b2f38cdd868b2c373561a865875d8e472e49cc47a4bbb1296846ca276f5989
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * Replaces the earlier mixed C/inline-asm source of this module.
 */
#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"

// Target: complete [0x081102F4, 0x081104DA), 486 bytes.
typedef struct {
    u16 state;
} Event;

typedef struct {
    u16 first[16][16];
    u16 second[16][32];
} Work;

typedef struct {
    s32 origin_x;
    s32 origin_y;
    s16 display_x;
    s16 display_y;
    s16 scale_x;
    s16 scale_y;
    u16 angle;
} AffineSource;

typedef struct {
    s16 pa;
    s16 pb;
    s16 pc;
    s16 pd;
    s32 x;
    s32 y;
} AffineTransform;

extern u16 gPaletteBuffer;
extern void CpuSet(const void *source, void *destination, u32 control);
extern void StopBackdrop(void);
extern void *func_080D3AF8(void);
extern void QueueDmaCopy16(void *record, const void *source, void *destination,
                          u32 count);
extern void SetDisplayMode(u8 value);
extern u32 GetMapBaseBits(u32 packed);
extern u32 GetTileBaseBits(u32 packed);
extern void SetBackgroundControl(u16 control, u8 layer);
extern void BgAffineSet(const AffineSource *source,
                          AffineTransform *destination, u32 count);
extern void SetBackgroundMatrix(const AffineTransform *transform, u8 layer);
extern void GetMapBackgrounds(u8 *first, u8 *second);
extern u16 GetFirstBlendTargetBit(u8);

int func_081102F4(void *unused, Event *event, Work *work)
{
    switch (event->state) {
    case 0: {
        /* CpuFill16(0xFFFF, work->second, 0x400): the SDK's vu16
         * temporary, spelled through a pointer until fftadecomp-kit#164.
         * The ROM loads 0xFFFF into r2 and copies it to r0 before the
         * store (0x08110346-0x0811034A). */
        u16 fill;
        u16 *source = &fill;
        *source = 0xFFFF;
        CpuSet(source, work->second, 0x01000200);
        break;
    }
    case 1:
        break;
    case 0x100:
        StopBackdrop();
        gPaletteBuffer = 0;
        QueueDmaCopy16(func_080D3AF8(), (void *)0x06005000, work, 0x100);
        event->state++;
        break;
    case 0x101: {
        u8 i;

        for (i = 0; i < 16; i++)
            CpuSet(work->first[i], work->second[i], 6);
        event->state++;
        break;
    }
    case 0x102:
        QueueDmaCopy16(func_080D3AF8(), work->second, (void *)0x06005000, 0x200);
        QueueDmaCopy16(func_080D3AF8(), work->second, (void *)0x06005400, 0x200);
        event->state++;
        break;
    case 0x103: {
        AffineSource source;
        AffineTransform transform;
        u8 first;
        u8 second;
        u32 control;

        QueueDmaCopy16(func_080D3AF8(), work->second, (void *)0x06005800, 0x200);
        QueueDmaCopy16(func_080D3AF8(), work->second, (void *)0x06005C00, 0x200);
        SetDisplayMode(1);
        control = GetMapBaseBits(0x06005000);
        SetBackgroundControl((u16)GetTileBaseBits(0x0600C000) | 0x8000 | control | 0x80, 2);
        source.origin_x = 0x3000;
        source.origin_y = 0x3000;
        source.display_x = 0x78;
        source.display_y = 0x50;
        source.scale_x = 0x100;
        source.scale_y = 0x100;
        source.angle = 0;
        BgAffineSet(&source, &transform, 1);
        SetBackgroundMatrix(&transform, 2);
        gDisplayRegisters.bldcnt_lo = 0x84;
        gDisplayRegisters.bldy_lo = 0x10;
        GetMapBackgrounds(&first, &second);
        gDisplayRegisters.winin_lo =
            0x3F & ~(GetFirstBlendTargetBit(first) | GetFirstBlendTargetBit(second));
        gDisplayRegisters.winout_lo = 0x10;
        event->state++;
        break;
    }
    case 0x104:
        event->state = 2;
        break;
    }
    return 0;
}
