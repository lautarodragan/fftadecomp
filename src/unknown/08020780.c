#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08020780.c; SHA256 3440950d094d814fd39b8f39b6c4fc85d429f4ed014033113c92cae795722e6a; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x08020780, 0x080207F4): 116 bytes, 55 instructions, no literal
 * pool.
 *
 * Returns 1 when the window's rectangle - its x, y and dimensions in tiles,
 * times 8 - overlaps the area that starts at the position GetMapTilemapOrigin
 * reports and has the sizes GetMapTilemapWidth and GetMapTilemapHeight return, else 0.
 */

typedef struct {
    u8 layer;
    u8 dimensions[2];
    u8 x;
    u8 y;
} MapWindow;

extern void GetMapTilemapOrigin(u16 *x, u16 *y);
extern u32 GetMapTilemapWidth(void);
extern u16 GetMapTilemapHeight(void);

u8 func_08020780(const MapWindow *window)
{
    s16 x = window->x * 8;
    s16 y = window->y * 8;
    s16 width = window->dimensions[0] * 8;
    s16 height = window->dimensions[1] * 8;
    s16 origin_x;
    s16 origin_y;
    u16 extent_x;
    u16 extent_y;

    GetMapTilemapOrigin((u16 *)&origin_x, (u16 *)&origin_y);
    extent_x = GetMapTilemapWidth();
    extent_y = GetMapTilemapHeight();
    if (x + width > origin_x && x < origin_x + extent_x &&
        y + height > origin_y && y < origin_y + extent_y)
        return 1;
    return 0;
}
