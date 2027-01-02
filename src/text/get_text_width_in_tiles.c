/* 0x080161BC GetTextWidthInTiles */
#include "ffta/unsigned_types.h"
extern u32 MeasureTextWidth(const u8 *text);
extern u32 RoundUpToMultiple(u16 value,u16 multiple);

u32 GetTextWidthInTiles(const u8 *text)
{
 u32 metric=MeasureTextWidth(text);
 metric=RoundUpToMultiple((u16)metric,8);
 return ((u16)metric)>>3;
}
