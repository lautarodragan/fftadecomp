typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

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

struct FillValues {
    u16 first;
    u16 second;
};

extern void CpuSetDisplay(const u16 *, u16 *, u32);
extern void SetFontPaletteMask(u32);
extern void InitializeFontTiles(u32, u32);
extern void CallTilemapFill(u32, u32, u32);

extern volatile u8 DisplayShadowBytes[] __asm__("g_control_flags_03000940");
extern u16 PaletteWorkHalfwords[] __asm__("data_03003860");
extern struct BackgroundLayer FirstBackgroundLayer __asm__("data_03000E60");
extern struct BackgroundLayer SecondBackgroundLayer __asm__("data_03000E80");
extern struct BackgroundLayer ThirdBackgroundLayer __asm__("data_030008B0");
extern struct BackgroundLayer FourthBackgroundLayer __asm__("data_03000990");
extern const volatile u32 TilemapFillCallbackWords[] __asm__("g_callbacks_0836D4B8");

#define DISPLAY_SHADOW DisplayShadowBytes
#define SHADOW_WORD(base, offset) (*(volatile u16 *)((base) + (offset)))
#define SHADOW_BYTE(addr, value)                                       \
    do {                                                                \
        (void)*(addr);                                                   \
        *(addr) = (u8)(value);                                           \
    } while (0)
#define SET_SHADOW_WORD(base, offset, value)                          \
    do {                                                                \
        (void)SHADOW_WORD(base, offset);                                \
        SHADOW_WORD(base, offset) = (u16)(value);                        \
    } while (0)
#define CLEAR_SHADOW_PAIR(base, first, second)                         \
    do {                                                                \
        u16 observed;                                                   \
        (void)SHADOW_WORD(base, first);                                 \
        SHADOW_WORD(base, first) = shadowZero;                           \
        observed = SHADOW_WORD(base, first);                            \
        SET_SHADOW_WORD(base, second, observed);                         \
    } while (0)

#define SET_BACKGROUND(layer, tiles, map)                             \
    do {                                                                \
        (layer)->tileAddress = (tiles);                                 \
        (layer)->mapAddress = (map);                                    \
        (layer)->scrollX = shadowZero;                                   \
        (layer)->scrollY = shadowZero;                                   \
        (layer)->mapHeight = 32;                                         \
        (layer)->mapWidth = 32;                                          \
    } while (0)

void InitializeSceneDisplayLayers(void) __asm__("CoreRegistered40_0013F438");
void InitializeSceneDisplayLayers(void)
{
    struct FillValues fill;
    u32 zero;
    u16 *fillSource;
    u32 shadowZero;
    u16 *paletteWork;
    u32 fillMode;
    volatile u8 *shadow;
    volatile u8 *cursor;
    register volatile u8 *aux __asm__("r0");
    volatile u8 *windowCursor;
    register struct BackgroundLayer *first __asm__("r8");
    struct BackgroundLayer *second;
    register struct BackgroundLayer *third __asm__("r0");
    struct BackgroundLayer *fourth;
    const volatile u32 *tilemapFillEntry;
    u32 fontTiles;

    fillSource = &fill.first;
    __asm__("" : "+l"(fillSource));
    zero = 0;
    __asm__("" : "+l"(zero));
    *(volatile u16 *)fillSource = (u16)zero;
    paletteWork = PaletteWorkHalfwords;
    fillMode = 0x01000100u;
    CpuSetDisplay(fillSource, paletteWork, fillMode);

    fillSource = &fill.second;
    __asm__("" : "+l"(fillSource));
    *(volatile u16 *)fillSource = (u16)zero;
    paletteWork += 0x100;
    CpuSetDisplay(fillSource, paletteWork, fillMode);

    shadow = DISPLAY_SHADOW;
    {
        register u32 observed __asm__("r0");
        (void)SHADOW_WORD(shadow, 10);
        shadowZero = 0;
        SHADOW_WORD(shadow, 10) = (u16)shadowZero;
        observed = SHADOW_WORD(shadow, 10);
        SET_SHADOW_WORD(shadow, 12, observed);
    }
    CLEAR_SHADOW_PAIR(shadow, 14, 16);
    CLEAR_SHADOW_PAIR(shadow, 18, 20);
    CLEAR_SHADOW_PAIR(shadow, 22, 24);

    {
        u32 setting;

        (void)SHADOW_WORD(shadow, 2);
        setting = 0x0e03;
        SHADOW_WORD(shadow, 2) = (u16)setting;
        (void)SHADOW_WORD(shadow, 4);
        setting = 0x0c03;
        SHADOW_WORD(shadow, 4) = (u16)setting;
        (void)SHADOW_WORD(shadow, 6);
        setting = 0x0a00;
        SHADOW_WORD(shadow, 6) = (u16)setting;
        (void)SHADOW_WORD(shadow, 8);
        setting = 0x0b00;
        SHADOW_WORD(shadow, 8) = (u16)setting;
    }

    cursor = shadow + 74;
    SHADOW_BYTE(cursor, 64);
    ++cursor;
    SHADOW_BYTE(cursor, 49);
    aux = shadow + 76;
    SHADOW_BYTE(aux, 16);
    windowCursor = shadow + 77;
    SHADOW_BYTE(windowCursor, zero);
    ++windowCursor;
    SHADOW_BYTE(windowCursor, 16);
    cursor = shadow + 68;
    SHADOW_BYTE(cursor, 56);
    ++cursor;
    SHADOW_BYTE(cursor, zero);
    cursor -= 3;
    SHADOW_BYTE(cursor, 49);
    ++cursor;
    SHADOW_BYTE(cursor, 50);
    cursor -= 8;
    SHADOW_BYTE(cursor, zero);
    --cursor;
    SHADOW_BYTE(cursor, zero);
    cursor += 5;
    SHADOW_BYTE(cursor, zero);
    --cursor;
    SHADOW_BYTE(cursor, zero);
    {
        register volatile u8 *evenByte __asm__("r0");
        volatile u8 *oddByte;
        evenByte = shadow + 60;
        SHADOW_BYTE(evenByte, zero);
        oddByte = shadow + 61;
        SHADOW_BYTE(oddByte, zero);
        evenByte = shadow + 64;
        SHADOW_BYTE(evenByte, zero);
        oddByte = shadow + 65;
        SHADOW_BYTE(oddByte, zero);
    }
    {
        u32 displayMode;
        displayMode = 0x1b40;
        SHADOW_WORD(shadow, 0) = (u16)displayMode;
    }

    first = &FirstBackgroundLayer;
    {
        struct BackgroundLayer *firstFields;
        u32 firstTiles;
        firstTiles = 0x06000000;
        firstFields = first;
        SET_BACKGROUND(firstFields, firstTiles, 0x06007000);
    }

    {
        u32 sharedTiles;

        second = &SecondBackgroundLayer;
        sharedTiles = 0x06002400;
        SET_BACKGROUND(second, sharedTiles, 0x06006000);

        third = &ThirdBackgroundLayer;
        SET_BACKGROUND(third, sharedTiles, 0x06005000);
    }

    fourth = &FourthBackgroundLayer;
    fontTiles = 0x06004c00;
    SET_BACKGROUND(fourth, fontTiles, 0x06005800);

    SetFontPaletteMask(255);
    InitializeFontTiles(fontTiles, 15);
    {
        u32 destination;
        register struct BackgroundLayer *firstFields __asm__("r1");
        u32 fillBytes;
        u32 firstFillBytes;
        u32 callback;
        tilemapFillEntry = TilemapFillCallbackWords;
        firstFields = first;
        destination = *(volatile u32 *)&firstFields->mapAddress;
        firstFillBytes = 2048;
        fillBytes = firstFillBytes;
        callback = *tilemapFillEntry;
        CallTilemapFill(destination, firstFillBytes, callback);

        destination = *(volatile u32 *)&second->mapAddress;
        callback = *tilemapFillEntry;
        CallTilemapFill(destination, fillBytes, callback);

        destination = *(volatile u32 *)&fourth->mapAddress;
        callback = *tilemapFillEntry;
        __asm__("" : "+l"(callback));
        CallTilemapFill(destination, fillBytes, callback);
    }
}
