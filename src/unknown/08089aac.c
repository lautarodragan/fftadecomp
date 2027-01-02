#include "ffta/unsigned_types.h"
extern u8 *NativeAlternateTextRoot;
extern void ClearTextTiles(void *,u16);
extern u32 DrawTextLine(void *,u32,const u8 *,u32,u32);
void ClearAndDrawNativeTextSpan(void *,const u8 *,u32,u32) asm("CoreGlobal36_00089AAC");
void ClearAndDrawNativeTextSpan(void *output,const u8 *text,u32 length,u32 style)
{
    ClearTextTiles(output,(u16)(length<<1));
    if (style == 0) {
        DrawTextLine(NativeAlternateTextRoot+1676,(u32)output,text,0,1);
    } else {
        DrawTextLine(NativeAlternateTextRoot+1676,(u32)output,text,1,1);
    }
}
