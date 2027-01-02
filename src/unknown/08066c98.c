#include "ffta/unsigned_types.h"
typedef signed int s32;
typedef struct NativeLayerWorkspace {u8 unknown00[16];u8 *buffer;} NativeLayerWorkspace;
struct MenuHead { u8 unknown_00[10]; u16 offset; u8 first; u8 second; u8 third; };
typedef void (*NativeDescriptorCopyFunction)(u8 *,const u8 *,s32);
extern NativeDescriptorCopyFunction gCopyBytes;
extern u8 NativeMenuAssetScratch[];
extern const u8 NativeMenuAssetBank[];
extern const u8 NativeMenuDescriptorTemplate[];
extern NativeLayerWorkspace gBackground2;
extern u32 DecompressLz(void *,const void *);
extern void CpuSet(const void *,void *,u32);
extern u16 SizeWindowForText(void *);
extern void *AllocateTaskMemory(u32);
extern void InitializeWindowOnDefaultLayers(void *,u8,u8,u8,u8,u16,u16,u16,u8);
extern void SaveWindowBackground(void *,void *);
extern void ClearTextTiles(void *,u16);
void InitializeNativeDescriptorMenu(u8 *) asm("RemainingCore48_00066C98");
void InitializeNativeDescriptorMenu(u8 *context)
{
    u8 *descriptor=context+24;
    u8 *window=context+40;
    u8 *asset=NativeMenuAssetScratch;
    DecompressLz(asset,NativeMenuAssetBank);
    CpuSet(asset+6272,gBackground2.buffer+17920,496);
    asset += 5888;
    CpuSet(asset,gBackground2.buffer+18912,32);
    gCopyBytes(descriptor,NativeMenuDescriptorTemplate,16);
    SizeWindowForText(descriptor);
    *(void **)(context+188)=AllocateTaskMemory(468);
    InitializeWindowOnDefaultLayers(window,descriptor[0],descriptor[1],descriptor[2],descriptor[3],
        *(u16 *)(descriptor+6),13,3,11);
    SaveWindowBackground(window,context+192);
    ClearTextTiles(gBackground2.buffer+
        (((u32)*(u16 *)(descriptor+14)+256)<<5),104);
    {
        struct MenuHead *head=(struct MenuHead *)context;

        head->offset=0;
        head->first=head->second=head->third=0;
    }
}
