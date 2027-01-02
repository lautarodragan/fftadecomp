#define ADDRESS_02003CB0 0x02003CB0
#define ADDRESS_03003980 0x03003980
#define ADDRESS_08393E78 0x08393E78
#define ADDRESS_083A9CA4 0x083A9CA4
#define ADDRESS_083AEEA4 0x083AEEA4
#define ADDRESS_083B4214 0x083B4214
#define ADDRESS_083D3D64 0x083D3D64

#include "ffta/unsigned_types.h"
struct NativeShopLanguageRow { const u8 *graphics; u32 unknown04; };
/* Only the low two bits of this existing save byte select the resource row. */
struct NativeShopSaveLanguage { u8 unknown00[0x2FC2]; u8 language:2; u8 unknown_language_flags:6; };
extern struct NativeShopSaveLanguage gNativeShopSaveLanguage;
extern u8 data_02003CB0[];
extern u8 data_03003980[];
extern const struct NativeShopLanguageRow data_08393E78[];
extern u32 DecodeNativeShopBytes(void *,const void *);
extern u32 DecodeNativeShopA7(const void *,void *,u16,u16);
extern void CopyNativeShopScreen(const void *,void *,u32);
extern u32 LoadNativeShopDescriptorTiles(void *,u16,u32);
extern void TransformNativeShopPalette(const u16 *,u16 *,u8,u8);

void LoadNativeShopScreenResources(void) __asm__("SceneTaskDependency_0006E960");
#define SCRATCH data_02003CB0
#define PALETTE data_03003980

void LoadNativeShopScreenResources(void)
{
    DecodeNativeShopBytes(SCRATCH,(const void *)ADDRESS_083B4214);
    CopyNativeShopScreen(SCRATCH + 0xD40,(void *)0x06009800,1248);
    CopyNativeShopScreen(SCRATCH + 0xA40,(void *)0x0600A1C0,384);
    CopyNativeShopScreen(SCRATCH + 0x1880,(void *)0x0600A4C0,128);
    CopyNativeShopScreen(SCRATCH + 0x1980,(void *)0x0600A5C0,112);
    CopyNativeShopScreen(SCRATCH + 0x1A60,(void *)0x0600A6A0,128);
    CopyNativeShopScreen(SCRATCH + 0x1B60,(void *)0x0600A7A0,128);
    CopyNativeShopScreen(SCRATCH + 0x1700,(void *)0x0600A8E0,32);
    DecodeNativeShopA7((const void *)ADDRESS_083A9CA4,SCRATCH,0,0);
    CopyNativeShopScreen(SCRATCH + 0x800,(void *)0x0600A8A0,32);
    CopyNativeShopScreen(SCRATCH + 0x240,(void *)0x06015800,320);
    DecodeNativeShopA7((const void *)ADDRESS_083D3D64,SCRATCH,0,0);
    CopyNativeShopScreen(SCRATCH + 0x1280,(void *)0x0600A920,64);
    DecodeNativeShopBytes(SCRATCH,(const void *)ADDRESS_083AEEA4);
    CopyNativeShopScreen(SCRATCH + 0x220,(void *)0x06015A80,96);
    LoadNativeShopDescriptorTiles(SCRATCH,832,5);
    LoadNativeShopDescriptorTiles(SCRATCH,838,6);
    LoadNativeShopDescriptorTiles(SCRATCH,844,2);
    DecodeNativeShopBytes(SCRATCH,(const void *)ADDRESS_083AEEA4);
    CopyNativeShopScreen(SCRATCH + 0x9A0,(void *)0x0600E680,32);
    CopyNativeShopScreen(data_08393E78[gNativeShopSaveLanguage.language].graphics + 288,PALETTE,16);
    TransformNativeShopPalette((const u16 *)(PALETTE + 128),(u16 *)(PALETTE - 64),64,40);
    TransformNativeShopPalette((const u16 *)(PALETTE + 160),(u16 *)(PALETTE - 32),64,40);
}
