/* 0x080161A0 GetTilemapIndex */
#include "windows/window.h"

u16 GetTilemapIndex(u8 x, u8 y, u8 stride)
{
    return y * stride + x;
}
