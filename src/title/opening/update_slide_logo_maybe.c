/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08140310.c
 * Original SHA-256: da6b75e046cd8b8d4a3c82da83707ed99d9aa8fc33a0443ae2b47655eb6d12a6
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
// Target 0x08140310, complete [0x08140310, 0x08140636), 806 bytes,
// 331 instructions: a five-phase screen fade/transition step.

#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"

typedef struct TransferRecord {
    u8 status;
    u8 kind;
    u8 unknown_02[2];
    const void *source;
    void *destination;
    u32 control;
    u8 unknown_10[8];
    struct TransferRecord *next;
} TransferRecord;

typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 unknown_0c;
    u8 unknown_0d;
    u8 *tiles;
    void *destination;
} Display08140310;

typedef struct PaletteTransition PaletteTransition;

typedef struct {
    u16 phase;
    u16 depth;
} PhaseStack08140310;

typedef struct {
    const void *unknown_00;
    const s32 *unknown_04;
    u8 unknown_08[0x0C];
    const void *graphic;
    const u8 *unknown_18;
    u8 unknown_1c;
    u8 visible;
    u8 unknown_1e[0x0E];
    TransferRecord transfers[4];
    u16 palette[16][16];
    s8 fade;
    u8 unknown_29d[3];
    PaletteTransition *transition;
    s16 timer;
    u8 unknown_2a6[2];
    PhaseStack08140310 machine;
    u16 stack[1];
} Screen08140310;

static inline void PushPhase08140310(PhaseStack08140310 *machine,
                                     Screen08140310 *screen)
{
    screen->stack[machine->depth++] = machine->phase;
}

static inline void PopPhase08140310(Screen08140310 *screen)
{
    PhaseStack08140310 *machine = &screen->machine;

    machine->phase = screen->stack[--machine->depth];
}

typedef void (*BufferFiller08140310)(void *destination, u32 size, u32 value);
typedef void (*BufferCopier08140310)(void *destination, const void *source,
                                     u32 size);

extern BufferFiller08140310 const gFillBytes[];
extern BufferCopier08140310 const gCopyBytes[];
extern u16 gPaletteBuffer[];
extern Display08140310 gBackground2;
extern Display08140310 gBackground3;
extern const u16 data_08998C60[];
extern const u16 data_08998900[];
extern const u8 data_0897D078[];
extern const u8 data_089A5658[];
extern const s32 data_089A55B8[];
extern const u8 data_089951A0[];
extern const u8 data_0899F31C[];
extern const u8 data_0899FB1C[];

extern void QueueDmaCopy16(TransferRecord *entry, const void *source,
                          void *destination, u16 count);
extern PaletteTransition *FadePaletteToColors(u16 start, u16 count, u16 duration,
                                        const u16 *source);
extern PaletteTransition *FadePaletteToWhite(u16 start, u16 count, u16 duration);
extern u32 IsPaletteEffectFinished(PaletteTransition *transition);
extern void *FreeFinishedPaletteEffect(PaletteTransition *transition);
extern void func_080A946C(Screen08140310 *screen);
extern void DrawSprite(const void *source, s32 x, s32 y, u8 obj_mode,
                          u8 mosaic, u8 color_256, u8 flip_x, u8 flip_y,
                          u32 value, u8 mode, u32 palette);

static inline void LoadFadePalette08140310(Screen08140310 *screen)
{
    gCopyBytes[0](gPaletteBuffer, screen->palette[15 - (screen->fade >> 1)], 0x20);
}

u32 UpdateSlideLogo_Maybe(Screen08140310 *screen, u8 skip)
{
    const void *graphic;
    s32 i;

    switch (screen->machine.phase) {
    case 0:
        {
            /* Each callback table's base is held in a register across its calls: the filler table
               is loaded into r6 at 0x08140350 and read at 0x08140358 and 0x08140368, and the copier
               table is loaded at 0x08140374, after both fills, and read at 0x0814037A and 0x0814038A.
               Indexing the tables directly at each call does not reproduce these bytes. */
            const BufferFiller08140310 *fill = gFillBytes;
            const BufferCopier08140310 *copy;

            fill[0](gPaletteBuffer + 0x100, 0x200, 0xFF);
            fill[0](gPaletteBuffer, 0x200, 0xFF);
            copy = gCopyBytes;
            copy[0](gPaletteBuffer, data_08998C60, 0x200);
            copy[0](screen->palette, data_08998C60, 0x200);
        }
        screen->transition = FadePaletteToColors(0x100, 0x100, 0x10, data_08998900);
        QueueDmaCopy16(&screen->transfers[0], data_0897D078, (void *)0x06010000,
                      0x4000);
        screen->visible = 1;
        screen->unknown_00 = data_089A5658;
        screen->unknown_04 = data_089A55B8;
        screen->unknown_18 = (const u8 *)data_089A55B8 + data_089A55B8[0];
        for (i = 0; i < 32; i++)
            func_080A946C(screen);
        gDisplayRegisters.bldcnt_lo = 0x48;
        gDisplayRegisters.bldcnt_hi = 0x34;
        gDisplayRegisters.bldalpha_lo = 8;
        gDisplayRegisters.bldalpha_hi = 8;
        screen->machine.phase = 2;
        PushPhase08140310(&screen->machine, screen);
        screen->machine.phase = 1;
        break;
    case 1:
        QueueDmaCopy16(&screen->transfers[1], data_089951A0,
                      gBackground2.tiles, 0x16F0);
        QueueDmaCopy16(&screen->transfers[2], data_0899F31C,
                      gBackground2.destination, 0x400);
        QueueDmaCopy16(&screen->transfers[3], data_0899FB1C,
                      gBackground3.destination, 0x400);
        PopPhase08140310(screen);
        break;
    case 2:
        graphic = screen->graphic;
        func_080A946C(screen);
        if (screen->transition && IsPaletteEffectFinished(screen->transition)) {
            FreeFinishedPaletteEffect(screen->transition);
            screen->transition = 0;
        }
        if (skip && screen->transition == 0)
            screen->timer = 0x60;
        if (screen->timer < 0x60)
            screen->timer++;
        else if (screen->transition == 0) {
            screen->transition = FadePaletteToWhite(0x100, 0x100, (skip ? 0x20 : 0x30));
            screen->machine.phase = 3;
        }
        if (!screen->visible || (skip && screen->timer >= 0x60)) {
            if (graphic && screen->graphic == 0)
                screen->graphic = graphic;
            screen->machine.phase = 3;
        }
        if (screen->graphic)
            DrawSprite(screen->graphic, 0x78, 0x70, 0, 0, 1, 0, 0, 0, 0, 0);
        break;
    case 3:
        graphic = screen->graphic;
        func_080A946C(screen);
        if (screen->fade < 32 && (!skip || screen->fade != 0)) {
            LoadFadePalette08140310(screen);
            screen->fade++;
        }
        if (IsPaletteEffectFinished(screen->transition) && (skip || screen->fade >= 32)) {
            FreeFinishedPaletteEffect(screen->transition);
            screen->machine.phase = 4;
            break;
        }
        if (!screen->visible && graphic && screen->graphic == 0)
            screen->graphic = graphic;
        if (screen->graphic)
            DrawSprite(screen->graphic, 0x78, 0x70, 0, 0, 1, 0, 0, 0, 0, 0);
        break;
    case 4:
        return 0;
    }
    return 1;
}
