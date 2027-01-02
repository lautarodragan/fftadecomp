#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0813BDD0.c; SHA256 9e43596a700ae781864f74ce1f88dc58ce79cf3443768c3bee5f216fbda6c2b3; original notices retained. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h"

// Complete target [0x0813BDD0, 0x0813BEEC): 284 bytes, 123 instructions
// and 8 literal words.

typedef struct {
    const void *source;
    void *destination;
    u32 control;
} DmaRegisters;

typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 width;
    u8 height;
    u8 *tiles;
    void *map;
} DisplayRecord;

typedef void (*ClearBuffer)(void *, u32);

extern DmaRegisters data_040000D4;
extern u16 gPaletteBuffer[];
extern DisplayRecord gBackground0;
extern u8 data_06008000[];
extern ClearBuffer const gClearBytes[];

extern void CpuFastSet(const void *source, void *destination, u32 control);

void InitializeLogoDisplay(void)
{
    u16 zero;
    u32 fill;

    {
        u16 *source = &zero;

        *source = 0;
        {
            /* plausible: DMA3 MMIO requires volatile writes and control readback. */
            volatile DmaRegisters *dma = &data_040000D4;
            dma->source = source;
            dma->destination = gPaletteBuffer;
            dma->control = 0x81000100;
            (void)dma->control;
        }
    }
    {
        u16 *source = &zero;

        *source = 0;
        {
            /* plausible: DMA3 MMIO requires volatile writes and control readback. */
            volatile DmaRegisters *dma = &data_040000D4;
            dma->source = source;
            dma->destination = gPaletteBuffer + 0x100;
            dma->control = 0x81000100;
            (void)dma->control;
        }
    }
    fill = 0;
    CpuFastSet(&fill, (void *)0x06000000, 0x01006000);

    gDisplayRegisters.bg0hofs = 0;
    gDisplayRegisters.bg0vofs = gDisplayRegisters.bg0hofs;
    gDisplayRegisters.bg0cnt = 0x3000;
    gDisplayRegisters.bldcnt_lo = 0;
    gDisplayRegisters.bldcnt_hi = 0;
    gDisplayRegisters.winout_lo = 0;
    gDisplayRegisters.winout_hi = 0;
    gDisplayRegisters.bldalpha_lo = 16;
    gDisplayRegisters.bldalpha_hi = 0;
    gDisplayRegisters.bldy_lo = 16;
    gDisplayRegisters.winin_lo = 0;
    gDisplayRegisters.winin_hi = 0;
    gDisplayRegisters.win0h_hi = 0;
    gDisplayRegisters.win0h_lo = 0;
    gDisplayRegisters.win0v_hi = 0;
    gDisplayRegisters.win0v_lo = 0;
    gDisplayRegisters.win1h_lo = 0;
    gDisplayRegisters.win1h_hi = 0;
    gDisplayRegisters.win1v_lo = 0;
    gDisplayRegisters.win1v_hi = 0;
    gDisplayRegisters.display = 0x140;

    gBackground0.tiles = (u8 *)0x06000000;
    gBackground0.map = data_06008000;
    gBackground0.vertical_offset = 0;
    gBackground0.horizontal_offset = 0;
    gBackground0.height = 32;
    gBackground0.width = 32;

    gClearBytes[0](data_06008000, 0x800);
}
