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

extern void CpuSetDisplay(const u16 *, u16 *, u32);
extern void SetFontPaletteMask(u32);
extern void InitializeFontTiles(u32, u32);
extern void CallTilemapFill(u32, u32, u32);

extern u16 PaletteWorkHalfwords[] __asm__("data_03003860");
extern struct BackgroundLayer FirstBackgroundLayer __asm__("data_03000E60");
extern struct BackgroundLayer SecondBackgroundLayer __asm__("data_03000E80");
extern struct BackgroundLayer ThirdBackgroundLayer __asm__("data_030008B0");
extern struct BackgroundLayer FourthBackgroundLayer __asm__("data_03000990");
extern const volatile u32 TilemapFillCallbackWords[] __asm__("g_callbacks_0836D4B8");
#define SHADOW g_control_flags_03000940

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
    const volatile u32 *callback = TilemapFillCallbackWords; \
    CallTilemapFill((layer).mapAddress, 2048, *callback); \
}

void InitializeSceneDisplayLayers(void) __asm__("CoreRegistered40_0013F438");

void InitializeSceneDisplayLayers(void)
{
    volatile u16 first_fill, second_fill;

    first_fill = 0;
    CpuSetDisplay((const u16 *)&first_fill, PaletteWorkHalfwords, 0x01000100);
    second_fill = 0;
    CpuSetDisplay((const u16 *)&second_fill, PaletteWorkHalfwords + 0x100, 0x01000100);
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
    SET_LAYER(FirstBackgroundLayer, 0x06000000, 0x06007000);
    SET_LAYER(SecondBackgroundLayer, 0x06002400, 0x06006000);
    SET_LAYER(ThirdBackgroundLayer, 0x06002400, 0x06005000);
    SET_LAYER(FourthBackgroundLayer, 0x06004C00, 0x06005800);
    SetFontPaletteMask(255);
    InitializeFontTiles(0x06004C00, 15);
    CLEAR_MAP(FirstBackgroundLayer);
    do CLEAR_MAP(SecondBackgroundLayer) while (0);
    CLEAR_MAP(FourthBackgroundLayer);
}
