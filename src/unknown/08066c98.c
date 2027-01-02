#include "ffta/unsigned_types.h"
typedef signed int s32;
typedef struct NativeLayerWorkspace {u8 unknown00[16];u8 *buffer;} NativeLayerWorkspace;
struct MenuHead { u8 unknown_00[10]; u16 offset; u8 first; u8 second; u8 third; };
typedef void (*NativeDescriptorCopyFunction)(u8 *,const u8 *,s32);
extern NativeDescriptorCopyFunction NativeDescriptorCopy;
extern u8 NativeMenuAssetScratch[];
extern const u8 NativeMenuAssetBank[];
extern const u8 NativeMenuDescriptorTemplate[];
extern NativeLayerWorkspace NativeMenuLayer;
extern u32 DecodeNativeMenuAsset(void *,const void *) asm("RetailCall_0800543c");
extern void CopyNativeMenuHalfwords(const void *,void *,u32) asm("RetailCall_0814186c");
extern u16 NormalizeNativeMenuDescriptor(void *) asm("RetailCall_08013b50");
extern void *AllocateNativeMenuBlock(u32) asm("RetailCall_08005b28");
extern void InitializeNativeMenuWindow(void *,u8,u8,u8,u8,u16,u16,u16,u8) asm("RetailCall_08017490");
extern void BindNativeMenuWindowBuffers(void *,void *) asm("RetailCall_08016bd8");
extern void ClearNativeMenuWindowText(void *,u16) asm("RetailCall_08013a88");
void InitializeNativeDescriptorMenu(u8 *) asm("RemainingCore48_00066C98");
void InitializeNativeDescriptorMenu(u8 *context)
{
    u8 *descriptor=context+24;
    u8 *window=context+40;
    u8 *asset=NativeMenuAssetScratch;
    DecodeNativeMenuAsset(asset,NativeMenuAssetBank);
    CopyNativeMenuHalfwords(asset+6272,NativeMenuLayer.buffer+17920,496);
    asset += 5888;
    CopyNativeMenuHalfwords(asset,NativeMenuLayer.buffer+18912,32);
    NativeDescriptorCopy(descriptor,NativeMenuDescriptorTemplate,16);
    NormalizeNativeMenuDescriptor(descriptor);
    *(void **)(context+188)=AllocateNativeMenuBlock(468);
    InitializeNativeMenuWindow(window,descriptor[0],descriptor[1],descriptor[2],descriptor[3],
        *(u16 *)(descriptor+6),13,3,11);
    BindNativeMenuWindowBuffers(window,context+192);
    ClearNativeMenuWindowText(NativeMenuLayer.buffer+
        (((u32)*(u16 *)(descriptor+14)+256)<<5),104);
    {
        struct MenuHead *head=(struct MenuHead *)context;

        head->offset=0;
        head->first=head->second=head->third=0;
    }
}
