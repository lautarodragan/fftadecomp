#include "ffta/unsigned_types.h"
typedef signed int s32;
extern u16 NativeAmountTextScratch[];
extern u8 NativeAmountTextSurface[];
extern u8 *NativeAmountTextRoot;
extern const u8 *const NativeAmountTextCatalog[];
extern u32 FormatNativeAmountText(u8 *,u16,u32) asm("RetailCall_080142dc");
extern u32 ResolveNativeAmountTextPosition(u32,u32,u32,u32) asm("RetailCall_0808b92c");
extern u32 RenderNativeAmountText(void *,u32,const u8 *,u32,u32) asm("RetailCall_08015110");
extern u32 MeasureNativeAmountText(const u8 *) asm("RetailCall_080161bc");
void RenderNativeInventoryAmountMessage(u32,const u8 *) asm("CoreRegion_0003E2E0");
void RenderNativeInventoryAmountMessage(u32 amount,const u8 *message)
{
    u16 *digits=NativeAmountTextScratch;
    s32 skipped;
    u32 width;

    FormatNativeAmountText((u8 *)digits,amount,5);
    for (skipped=0; skipped<5; skipped++) {
        if (digits[skipped]!=0x1881) break;
    }
    digits += skipped;
    RenderNativeAmountText(NativeAmountTextRoot+3148,
        ResolveNativeAmountTextPosition(5,(u32)NativeAmountTextSurface,0,0),(const u8 *)digits,1,1);
    width=(u16)MeasureNativeAmountText((const u8 *)digits);
    RenderNativeAmountText(NativeAmountTextRoot+3148,
        ResolveNativeAmountTextPosition(5,(u32)NativeAmountTextSurface,width,0),NativeAmountTextCatalog[732],1,1);
    RenderNativeAmountText(NativeAmountTextRoot+3148,
        ResolveNativeAmountTextPosition(5,(u32)NativeAmountTextSurface,0,2),message,1,1);
}
asm("\n.global NativeAmountTextSurface\n.set NativeAmountTextSurface,0x0600afe0\n\n\n\n\n\n");
