/* 0x08017B1C SetListRowTextPalette */
#include "windows/window.h"

extern void ColorListRow(List *list, s8 row, u8 palette, u8 width);

/* row: on the screen, 0 is the first visible one. palette 0xFF: the one of the list. */
void SetListRowTextPalette(List *list, u32 row_arg, u32 palette_arg)
{
    u8 row = row_arg;
    u8 palette = palette_arg;

    if (!(list->flags & LIST_COLOR_LOCKED))
        ColorListRow(list, (s8)row, palette, list->width);
}
