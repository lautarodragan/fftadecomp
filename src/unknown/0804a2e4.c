#include "ffta/unsigned_types.h"
extern u8 NativeHeadingScratch[];
extern const u8 NativeHeadingPrefix[];
extern const u8 NativeHeadingMiddle[];
extern const u8 NativeHeadingSeparator[];
extern const u8 *NativeHeadingNames[];
extern const u8 *NativeHeadingTextBank[];
extern u8 *NativeHeadingRoot;
extern u8 NativeHeadingSurface[];
extern void FormatNativeHeadingParts(u8*,const u8*,const u8*,const u8*,const u8*,const u8*) asm("RetailCall_08038d80");
extern u32 MeasureNativeHeadingTiles(const u8*) asm("RetailCall_080161bc");
extern u32 ResolveNativeHeadingPosition(u32,u32,u32,u32) asm("RetailCall_0808b92c");
extern u32 RenderNativeHeadingTokens(void*,u32,const u8*,u32,u32) asm("RetailCall_08015110");
#define HEADING_POINTER(base,offset) (*(u8 **)((base)+(offset)))
#define HEADING_HALFWORD(base,offset) (*(u16 *)((base)+(offset)))
void RenderNativeHeadingLines(void) asm("CoreRegion_0004A2E4");
void RenderNativeHeadingLines(void)
{
    u8 *formatted=NativeHeadingScratch;

    FormatNativeHeadingParts(formatted,NativeHeadingPrefix,
        NativeHeadingNames[HEADING_HALFWORD(HEADING_POINTER(NativeHeadingRoot,4),32)],
        NativeHeadingMiddle,NativeHeadingSeparator,NativeHeadingTextBank[26]);
    if((u16)MeasureNativeHeadingTiles(formatted)<=25) {
        RenderNativeHeadingTokens(NativeHeadingRoot+3148,
            ResolveNativeHeadingPosition(4,(u32)NativeHeadingSurface,0,0),formatted,0,1);
    } else {
        RenderNativeHeadingTokens(NativeHeadingRoot+3148,
            ResolveNativeHeadingPosition(4,(u32)NativeHeadingSurface,0,0),
            NativeHeadingNames[HEADING_HALFWORD(HEADING_POINTER(NativeHeadingRoot,4),32)],0,1);
        RenderNativeHeadingTokens(NativeHeadingRoot+3148,
            ResolveNativeHeadingPosition(4,(u32)NativeHeadingSurface,0,2),NativeHeadingTextBank[26],0,1);
    }
}
asm("\n\n\n\n\n\n\n.global NativeHeadingSurface\n.set NativeHeadingSurface,0x06009960\n\n\n\n");
