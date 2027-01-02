/* 0x08013AAC GetWindowWidthForText */
#include "windows/window.h"

u32 GetWindowWidthForText(u8 width, u16 flags)
{
    if (flags & WINDOW_NO_SIDE_MARGINS)
        return width;
    return (u8)(width + 2);
}
