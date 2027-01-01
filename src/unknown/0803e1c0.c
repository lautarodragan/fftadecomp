#include "ffta/unsigned_types.h"
typedef signed int s32;
extern u16 NativeQuantityTextScratch[];
extern u8 NativeQuantityTextSurface[];
extern u8 *NativeQuantityTextRoot;
extern const u8 *const NativeQuantityLabels[];
extern const u8 *CreateNativeQuantityWindow(u32,u8 *,u32,u32,u16,const u8 *,s32,s32,u8) asm("RetailCall_08037a30");
extern u32 FormatNativeQuantityText(u8 *,u16,u32) asm("RetailCall_080142dc");
extern u32 ResolveNativeQuantityTextPosition(u32,u32,u32,u32) asm("RetailCall_0808b92c");
extern u32 RenderNativeQuantityText(void *,u32,const u8 *,u32,u32) asm("RetailCall_08015110");
extern u32 MeasureNativeQuantityText(const u8 *) asm("RetailCall_080161bc");
void RenderNativeResourceQuantityMessage(u32,u32,const u8 *,s32) asm("CoreRegion_0003E1C0");
void RenderNativeResourceQuantityMessage(u32 resource_id,u32 quantity,const u8 *message,s32 kind)
{
    u16 id=resource_id;
    u8 count=quantity;

    CreateNativeQuantityWindow(5,NativeQuantityTextSurface,0,0,id,0,kind,2,1);
    if (count>1) {
        u16 *digits=NativeQuantityTextScratch;
        s32 skipped;
        u32 width;

        FormatNativeQuantityText((u8 *)digits,count,2);
        for (skipped=0; skipped<5; skipped++) {
            if (digits[skipped]!=0x1881) break;
        }
        digits += skipped;
        RenderNativeQuantityText(NativeQuantityTextRoot+3148,
            ResolveNativeQuantityTextPosition(5,(u32)NativeQuantityTextSurface,0,2),(const u8 *)digits,1,1);
        width=(u16)MeasureNativeQuantityText((const u8 *)digits);
        RenderNativeQuantityText(NativeQuantityTextRoot+3148,
            ResolveNativeQuantityTextPosition(5,(u32)NativeQuantityTextSurface,width,2),NativeQuantityLabels[17],1,1);
        RenderNativeQuantityText(NativeQuantityTextRoot+3148,
            ResolveNativeQuantityTextPosition(5,(u32)NativeQuantityTextSurface,4,2),message,1,1);
    } else {
        RenderNativeQuantityText(NativeQuantityTextRoot+3148,
            ResolveNativeQuantityTextPosition(5,(u32)NativeQuantityTextSurface,0,2),message,1,1);
    }
}
asm("\n.global NativeQuantityTextSurface\n.set NativeQuantityTextSurface,0x0600afe0\n\n\n\n\n\n\n");
