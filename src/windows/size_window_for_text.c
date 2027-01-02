/* 0x08013B50 SizeWindowForText */
#include "windows/window.h"

struct TextWindowSize {
    u8 x;
    u8 y;
    u8 width;       /* in: of the text in tiles, out: of the window */
    u8 height;      /* in: lines of text, out: rows of the window */
    u16 unknown_04;
    u16 flags;      /* enum WindowFlag */
};

/* Returns how many tiles the text needs. */
u16 SizeWindowForText(struct TextWindowSize *size)
{
    size->width = GetWindowWidthForText(size->width, size->flags);
    size->height = GetWindowHeightForText(size->height, size->flags);
    return CountWindowTextTiles(size->width, size->height, size->flags);
}
