#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08135984.c; SHA256 863e7bd67d4b46b4a7105eb580dcf255ba96e77f0eb7961a99700274a171c4d3; original notices retained. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/control_flags.h"

// Complete target [0x08135984, 0x08135B40): 444 bytes, 178 instructions
// and 19 literal words.

typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 unknown_0c;
    u8 unknown_0d;
    u8 *tiles;
    u8 *destination;
} Display08135984;

typedef struct {
    const void *source;
    void *destination;
    u32 control;
} DmaRegisters08135984;

extern DmaRegisters08135984 data_040000D4;
extern u16 gPaletteBuffer[];
extern u8 data_06008000[];
extern u8 data_0600E800[];
extern u8 data_0600F000[];
extern u8 data_0600F800[];
extern Display08135984 gBackground0;
extern Display08135984 gBackground1;
extern Display08135984 gBackground2;
extern Display08135984 gBackground3;
extern void (*gClearBytes[])(void *, u32);

extern u8 GetLoadScreenOrigin(void);
extern void func_08135D38(void);
extern void CpuFastSet(const void *source, void *destination, u32 control);

void func_08135984(void)
{
    u16 fill;
    u32 zero;

    /* Each arm fills both halves of gPaletteBuffer with its own value, in the
     * text of src/08135B40.c, which has the same bytes here.  The ROM keeps
     * the start of each arm (mov r0, sp at 0x08135994 and 0x0813599A; the
     * 0x7FFF goes through r1 into r4 at 0x0813599C-0x0813599E) and shares
     * the rest from 0x081359A0.  With the value chosen first and one pair
     * of fills, the 0x7FFF is loaded straight into r4. */
    if (GetLoadScreenOrigin() == 2) {
        u16 *source = &fill;

        *source = 0;
        {
            // plausible: DMA3 MMIO requires volatile writes and control readback.
            volatile DmaRegisters08135984 *dma = &data_040000D4;

            dma->source = source;
            dma->destination = gPaletteBuffer;
            dma->control = 0x81000100;
            (void)dma->control;

            fill = 0;
            dma->source = source;
            dma->destination = gPaletteBuffer + 0x100;
            dma->control = 0x81000100;
            (void)dma->control;
        }
    } else {
        u16 *source = &fill;

        *source = 0x7FFF;
        {
            // plausible: DMA3 MMIO requires volatile writes and control readback.
            volatile DmaRegisters08135984 *dma = &data_040000D4;

            dma->source = source;
            dma->destination = gPaletteBuffer;
            dma->control = 0x81000100;
            (void)dma->control;

            fill = 0x7FFF;
            dma->source = source;
            dma->destination = gPaletteBuffer + 0x100;
            dma->control = 0x81000100;
            (void)dma->control;
        }
    }

    zero = 0;
    CpuFastSet(&zero, (void *)0x06000000, 0x01006000);

    gDisplayRegisters.bg0hofs = 0;
    gDisplayRegisters.bg0vofs = gDisplayRegisters.bg0hofs;
    gDisplayRegisters.bg1hofs = 0;
    gDisplayRegisters.bg1vofs = gDisplayRegisters.bg1hofs;
    gDisplayRegisters.bg2hofs = 0;
    gDisplayRegisters.bg2vofs = gDisplayRegisters.bg2hofs;
    gDisplayRegisters.bg3hofs = 0;
    gDisplayRegisters.bg3vofs = gDisplayRegisters.bg3hofs;
    gDisplayRegisters.bg0cnt = 0x3D83;
    gDisplayRegisters.bg1cnt = 0x3E0A;
    gDisplayRegisters.bg2cnt = 0x3F08;
    gDisplayRegisters.bldcnt_lo = 0x42;
    gDisplayRegisters.bldcnt_hi = 3;
    gDisplayRegisters.winout_lo = 0x2F;
    gDisplayRegisters.winout_hi = 0;

    /* func_08135D38 stores 7 and 0xC to bldalpha (0x0300098C, 0x0300098D),
     * the two fields src/08135B40.c sets here itself. */
    func_08135D38();

    gDisplayRegisters.bldy_lo = 0x10;
    gDisplayRegisters.winin_lo = 0x3F;
    gDisplayRegisters.winin_hi = 0x3F;
    gDisplayRegisters.win0h_hi = 0x40;
    gDisplayRegisters.win0h_lo = 0xB0;
    gDisplayRegisters.win0v_hi = 0;
    gDisplayRegisters.win0v_lo = 0xA0;
    gDisplayRegisters.win1h_hi = 0;
    gDisplayRegisters.win1h_lo = 0xF0;
    gDisplayRegisters.win1v_hi = 0x48;
    gDisplayRegisters.win1v_lo = 0x86;
    gDisplayRegisters.display = 0xF740;

    gBackground0.tiles = (u8 *)0x06000000;
    gBackground0.destination = data_0600E800;
    gBackground0.vertical_offset = 0;
    gBackground0.horizontal_offset = 0;
    gBackground0.unknown_0d = 0x20;
    gBackground0.unknown_0c = 0x20;

    gBackground1.tiles = data_06008000;
    gBackground1.destination = data_0600F000;
    gBackground1.vertical_offset = 0;
    gBackground1.horizontal_offset = 0;
    gBackground1.unknown_0d = 0x20;
    gBackground1.unknown_0c = 0x20;

    gBackground2.tiles = data_06008000;
    gBackground2.destination = data_0600F800;
    gBackground2.vertical_offset = 0;
    gBackground2.horizontal_offset = 0;
    gBackground2.unknown_0d = 0x20;
    gBackground2.unknown_0c = 0x20;

    /* Called through the table, as src/0813FD78.c clears its maps.  The
     * table is not const: the ROM loads the entry again for each call
     * (0x08135ACE, 0x08135AD8, 0x08135AE4). */
    gClearBytes[0](gBackground0.destination, 0x800);
    gClearBytes[0](gBackground1.destination, 0x800);
    /* The third clear uses the prior BG3 destination. BG2 was configured above. */
    gClearBytes[0](gBackground3.destination, 0x800);
}
