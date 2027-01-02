/* Upstream reuse/adaptation: https://github.com/shubshub/fftadecomp
 * aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/08137CC4/08137CC4.c
 * Git blob 706cfe7261d7fb826c0a3722cfa4e6d3b7773183.
 * Original body unchanged; same UI362-137CC4 export-name-only adaptation.
 */
#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/ffta.h" /* Source reuse: shubshub/fftadecomp aac1e1343862fc1cfc96148120ca2c6e1336334b, Parked/08137CC4/08137CC4.c; original notices retained, no additional license grant. */
#include "abi/upstream/shubshub/headers-d50b4fb21d3fa8cf-raw/control_flags.h"

typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 width;
    u8 height;
    u8 *tiles;
    void *destination;
} Display08137CC4;

typedef struct {
    u8 unknown_00[0x08];
    void *destination_e80;
    void *destination_e60;
    void *destination_990;
    void *destination_8b0;
} Screens08137CC4;

extern u16 gPaletteBuffer[];
extern Display08137CC4 gBackground0;
extern Display08137CC4 gBackground1;
extern Display08137CC4 gBackground2;
extern Display08137CC4 gBackground3;
extern Screens08137CC4 *gSaveScreen;
extern u8 data_06008000[];
extern u8 data_06006800[];
extern u8 data_06006000[];
extern u8 data_06005800[];
extern u8 data_06005000[];
extern void CpuSet(const void *source, void *destination, u32 control);

// Complete target: [0x08137CC4, 0x08137EC4), 512 bytes.
void InitializeSaveScreenDisplay(void)
{
    u16 first;
    u16 second;
    u16 *p = &first;

    *p = 0;
    CpuSet(p, gPaletteBuffer, 0x01000100);
    p = &second;
    *p = 0;
    CpuSet(p, gPaletteBuffer + 0x100, 0x01000100);

    gDisplayRegisters.bg0vofs = gDisplayRegisters.bg0hofs = 0;
    gDisplayRegisters.bg1vofs = gDisplayRegisters.bg1hofs = 0;
    gDisplayRegisters.bg2vofs = gDisplayRegisters.bg2hofs = 0;
    gDisplayRegisters.bg3vofs = gDisplayRegisters.bg3hofs = 0;
    gDisplayRegisters.bg0cnt = 0xAD0B;
    gDisplayRegisters.bg1cnt = 0xAC09;
    gDisplayRegisters.bg2cnt = 0x2B0A;
    gDisplayRegisters.bg3cnt = 0x2A08;
    gDisplayRegisters.winin_lo = gDisplayRegisters.winin_hi = 0;
    gDisplayRegisters.win0h_hi = gDisplayRegisters.win0h_lo =
        gDisplayRegisters.win0v_hi = gDisplayRegisters.win0v_lo = 0;
    gDisplayRegisters.win1h_lo = gDisplayRegisters.win1h_hi =
        gDisplayRegisters.win1v_lo = gDisplayRegisters.win1v_hi = 0;
    gDisplayRegisters.display = 0x1F40;
    gDisplayRegisters.bldcnt_lo = 0x44;
    gDisplayRegisters.bldcnt_hi = 0x13;
    gDisplayRegisters.bldy_lo = 0;
    gDisplayRegisters.bldalpha_lo = 13;
    gDisplayRegisters.bldalpha_hi = 8;
    gDisplayRegisters.winin_lo = gDisplayRegisters.winin_hi = 0;
    gDisplayRegisters.winout_lo = 0x3F;
    gDisplayRegisters.winout_hi = 0;
    gDisplayRegisters.win0h_hi = gDisplayRegisters.win0v_hi =
        gDisplayRegisters.win0h_lo = gDisplayRegisters.win0v_lo = 0;

    gBackground0.tiles = data_06008000;
    gBackground0.destination = data_06006800;
    gBackground0.vertical_offset = 0;
    gBackground0.horizontal_offset = 0;
    gBackground0.width = 32;
    gBackground0.height = 32;
    gBackground1.tiles = data_06008000;
    gBackground1.destination = data_06006000;
    gBackground1.vertical_offset = 0;
    gBackground1.horizontal_offset = 0;
    gBackground1.width = 32;
    gBackground1.height = 32;
    gBackground2.tiles = data_06008000;
    gBackground2.destination = data_06005800;
    gBackground2.vertical_offset = 0;
    gBackground2.horizontal_offset = 0;
    gBackground2.width = 32;
    gBackground2.height = 32;
    gBackground3.tiles = data_06008000;
    gBackground3.destination = data_06005000;
    gBackground3.vertical_offset = 0;
    gBackground3.horizontal_offset = 0;
    gBackground3.width = 32;
    gBackground3.height = 32;

    gSaveScreen->destination_e60 = gBackground0.destination;
    gSaveScreen->destination_e80 = gBackground1.destination;
    gSaveScreen->destination_8b0 = gBackground2.destination;
    gSaveScreen->destination_990 = gBackground3.destination;
}
