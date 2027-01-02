/* 0x0813F438 InitializeOpeningPictures */
#include "abi/upstream/shubshub/pin-f6df61ff/control_flags.h"
struct BackgroundLayer {
    u32 reserved00;
    u32 scrollY;
    u32 scrollX;
    u8 mapWidth;
    u8 mapHeight;
    u16 reserved0E;
    u32 tileAddress;
    u32 mapAddress;
};

extern void CpuSet(const u16 *, u16 *, u32);
extern void ClearPaletteColor(u32);
extern void FillTile(u32, u32);
extern void CallTilemapFill(u32, u32, u32);

extern u16 gPaletteBuffer[];
extern struct BackgroundLayer gBackground0;
extern struct BackgroundLayer gBackground1;
extern struct BackgroundLayer gBackground2;
extern struct BackgroundLayer gBackground3;
extern const volatile u32 gClearBytes[];
#define SHADOW gDisplayRegisters

#define SET_LAYER(layer, tiles, map) { \
    (layer).tileAddress = (tiles); \
    (layer).mapAddress = (map); \
    (layer).scrollX = 0; \
    (layer).scrollY = 0; \
    (layer).mapHeight = 32; \
    (layer).mapWidth = 32; \
}

/* The callback cell's address is taken before the other arguments. */
#define CLEAR_MAP(layer) { \
    const volatile u32 *callback = gClearBytes; \
    CallTilemapFill((layer).mapAddress, 2048, *callback); \
}

void InitializeOpeningPictures(void);

void InitializeOpeningPictures(void)
{
    volatile u16 first_fill, second_fill;

    first_fill = 0;
    CpuSet((const u16 *)&first_fill, gPaletteBuffer, 0x01000100);
    second_fill = 0;
    CpuSet((const u16 *)&second_fill, gPaletteBuffer + 0x100, 0x01000100);
    SHADOW.bg0vofs = SHADOW.bg0hofs = 0;
    SHADOW.bg1vofs = SHADOW.bg1hofs = 0;
    SHADOW.bg2vofs = SHADOW.bg2hofs = 0;
    SHADOW.bg3vofs = SHADOW.bg3hofs = 0;
    SHADOW.bg0cnt = 0x0E03;
    SHADOW.bg1cnt = 0x0C03;
    SHADOW.bg2cnt = 0x0A00;
    SHADOW.bg3cnt = 0x0B00;
    SHADOW.bldcnt_lo = 64;
    SHADOW.bldcnt_hi = 49;
    SHADOW.bldalpha_lo = 16;
    SHADOW.bldalpha_hi = 0;
    SHADOW.bldy_lo = 16;
    SHADOW.winout_lo = 56;
    SHADOW.winout_hi = 0;
    SHADOW.winin_lo = 49;
    SHADOW.winin_hi = 50;
    SHADOW.win0h_hi = 0;
    SHADOW.win0h_lo = 0;
    SHADOW.win0v_hi = 0;
    SHADOW.win0v_lo = 0;
    SHADOW.win1h_lo = 0;
    SHADOW.win1h_hi = 0;
    SHADOW.win1v_lo = 0;
    SHADOW.win1v_hi = 0;
    SHADOW.display = 0x1B40;
    SET_LAYER(gBackground0, 0x06000000, 0x06007000);
    SET_LAYER(gBackground1, 0x06002400, 0x06006000);
    SET_LAYER(gBackground2, 0x06002400, 0x06005000);
    SET_LAYER(gBackground3, 0x06004C00, 0x06005800);
    ClearPaletteColor(255);
    FillTile(0x06004C00, 15);
    CLEAR_MAP(gBackground0);
    do CLEAR_MAP(gBackground1) while (0);
    CLEAR_MAP(gBackground3);
}
