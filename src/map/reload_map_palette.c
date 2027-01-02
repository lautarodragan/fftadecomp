/* 0x0801AECC ReloadMapPalette */
#include "map/map.h"

extern u16 gPaletteBuffer[];
extern void GetMapPaletteRange(u8 *first, u8 *count);
extern void CopyMapPalette(s16 map, void *destination);
extern u8 GetMapBackdrop(s16 map);
extern void ChangeBackdrop(u16 backdrop);

void ReloadMapPalette(void)
{
    u8 first;
    u8 count;

    GetMapPaletteRange(&first, &count);
    CopyMapPalette(-1, gPaletteBuffer + first * 16);
    ChangeBackdrop(GetMapBackdrop(-1));
}
