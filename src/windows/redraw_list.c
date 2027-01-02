/* 0x08017AD8 RedrawList */
#include "windows/window.h"

extern void PlaceListTiles(List *list, u8 width);

void RedrawList(List *list)
{
    PlaceListTiles(list, list->inner_width);
    DrawList(list, (u16)(list->top_row * 2));
}
