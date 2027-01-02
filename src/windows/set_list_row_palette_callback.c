/* 0x08017AC4 SetListRowPaletteCallback */
#include "windows/window.h"

/* Sets flag 2 of the list as well. */
void SetListRowPaletteCallback(List *list, u8 (*get_row_palette)(void *, u16), void *context)
{
    list->flags |= LIST_LEFT_ICON;
    list->get_row_palette = get_row_palette;
    list->context = context;
}
