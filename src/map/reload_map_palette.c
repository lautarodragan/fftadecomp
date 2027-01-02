/* 0x0801AECC ReloadMapPalette */
#include "ffta/unsigned_types.h"
typedef signed short s16;
extern void GetMapPaletteRange(u8 *,u8 *);
extern void CopyMapPalette(s16,const u8 *);
extern u32 GetMapBackdrop(s16);
extern void ChangeBackdrop(u16);
extern u8 gScenePaletteBuffer[];

void ReloadMapPalette(void)
{
    u8 selection[2];
    GetMapPaletteRange(&selection[0],&selection[1]);
    CopyMapPalette(-1,gScenePaletteBuffer+((u32)selection[0]<<5));
    ChangeBackdrop((u8)GetMapBackdrop(-1));
}
