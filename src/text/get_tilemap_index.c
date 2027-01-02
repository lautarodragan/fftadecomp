/* 0x080161A0 GetTilemapIndex */
#include "ffta/unsigned_types.h"
u32 GetTilemapIndex(u32 input_x,u32 input_y,u32 input_stride)
{
 u8 x=input_x;
 u8 y=input_y;
 u8 stride=input_stride;
 return (u16)(y*stride+x);
}
