/* 0x080161BC GetTextWidthInTiles */
#include "text/text.h"

extern u16 RoundUpToMultiple(u16 value, u16 multiple);

u32 GetTextWidthInTiles(const u8 *text)
{
    return RoundUpToMultiple(MeasureTextWidth(text), 8) >> 3;
}
