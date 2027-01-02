#include "ffta/unsigned_types.h"
typedef signed int s32;
struct OverlayWindowDescriptor { u8 x,y,columns,rows; u16 unknown04,selector; u8 advance; u8 unknown09[7]; };
struct WindowLayerPrefix { u8 unknown00[20]; u32 buffer; };
typedef void (*ByteCopyRoutine)(u8 *,const u8 *,s32);
extern u8 *OverlayMenuRoot;
extern const ByteCopyRoutine gCopyBytes;
extern const u8 OverlayWindowTemplate[];
extern struct WindowLayerPrefix gBackground3,gBackground2;
extern u16 SizeWindowForText(struct OverlayWindowDescriptor *);
extern void InitializeWindow(u8 *,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32,u32);
extern void SetUpWindowLabels(struct OverlayWindowDescriptor *,u8 *,u8 *);
extern void OpenWindow(u8 *,u32);
extern u8 ReadOverlayWindowReadiness(void);
extern u32 StartVBlankJob(u8 (*)(void),u32);

void InitializeMenuOverlayWindow(void) __asm__("CoreRegion_0004EBD0");
void InitializeMenuOverlayWindow(void)
{
    u8 *root = OverlayMenuRoot;
    u8 *window = root+592;
    struct OverlayWindowDescriptor *descriptor = (struct OverlayWindowDescriptor *)(root+636);
    u32 callback_slot;
    gCopyBytes((u8 *)descriptor,OverlayWindowTemplate,16);
    SizeWindowForText(descriptor);
    InitializeWindow(window,gBackground3.buffer,gBackground2.buffer,
        descriptor->x,descriptor->y,descriptor->columns,descriptor->rows,
        descriptor->selector,32,5,1,12);
    SetUpWindowLabels(descriptor,window,OverlayMenuRoot+1308);
    {
        u32 enable_mask = 1 | (window[28]);
        window[28] = (u8)enable_mask;
    }
    OpenWindow(window,descriptor->advance);
    callback_slot = StartVBlankJob(ReadOverlayWindowReadiness,(u32)OverlayMenuRoot);
    OverlayMenuRoot[0] = (u8)callback_slot;
}
