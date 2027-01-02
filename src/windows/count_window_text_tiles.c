/* 0x08013B08 CountWindowTextTiles */
#include "windows/window.h"

/* width and height are the ones of the window. */
u16 CountWindowTextTiles(u8 window_width, u8 window_height, u16 flags)
{
    u8 width = window_width;
    u8 height = window_height;
    u16 low_border = flags & (WINDOW_NOTICE | WINDOW_CAPTION | WINDOW_BUBBLE);

    if (!(flags & WINDOW_NO_SIDE_MARGINS))
        width -= 2;
    if (flags & WINDOW_NO_ROW_MARGINS)
        height += 2;
    if (!low_border)
        height -= 1;
    return width * height * 2;
}
