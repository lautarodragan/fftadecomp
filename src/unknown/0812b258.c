#include "ffta/unsigned_types.h"
extern u8 NameEditorScratch[] ;
extern u8 gBackground3[] ;
extern u16 NameEditorPaletteBank[] ;
extern const u8 NameEditorPrimaryTiles[] ;
extern const u8 NameEditorSecondaryTiles[] ;
extern const u16 NameEditorPageMap[] ;
extern void DecompressLz(void *,const void *);
extern void CopyNameEditorMap(void *,u32,u32,const void *,u32,u32) asm("RetailCall_0802b4a8");
extern const void *GetNameEditorPrimaryPalette(u32) asm("RetailCall_080cbabc");
extern const void *GetNameEditorSecondaryPalette(u32) asm("RetailCall_080cba84");
extern void CpuSet(const void *,void *,u32);

void InitializeNativeNameEditorResources(void) asm("CoreRegion_0012B258");
void InitializeNativeNameEditorResources(void)
{
    u8 saved_surface_byte;
    const void *palette;
    u16 *palette_destination;
    DecompressLz(NameEditorScratch,NameEditorPrimaryTiles);
    CpuSet(NameEditorScratch,(void *)0x06015800,1408);
    DecompressLz(NameEditorScratch,NameEditorSecondaryTiles);
    CpuSet(NameEditorScratch,(void *)0x06009c00,832);
    saved_surface_byte=gBackground3[12];
    gBackground3[12]=32;
    CopyNameEditorMap(gBackground3,1,1,NameEditorPageMap,22,17);
    gBackground3[12]=saved_surface_byte;
    palette=GetNameEditorPrimaryPalette(24);
    palette_destination=NameEditorPaletteBank;
    CpuSet(palette,palette_destination,16);
    palette=GetNameEditorSecondaryPalette(11);
    palette_destination+=64;
    CpuSet(palette,palette_destination,16);
}
