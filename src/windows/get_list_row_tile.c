/* 0x08017B9C GetListRowTile */
#include "windows/window.h"

/* The tiles for the text at a row of the screen. */
u32 GetListRowTile(const List *list, u32 row)
{
    s16 sum = (u16)(list->top_row + (s8)row);
    u32 index;
    u32 tiles_per_row;
    u32 stored_row;

    if (sum < 0)
        index = 0;
    else if (sum > list->row_count - 1)
        index = (u16)list->row_count - 1;
    else
        index = (u16)sum;
    index = (u16)index;
    stored_row = (u16)((s32)index % list->stored_rows);
    tiles_per_row = (u32)list->inner_width * 2;
    return (u16)(stored_row * tiles_per_row + list->tile);
}
