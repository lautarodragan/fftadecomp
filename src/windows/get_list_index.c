/* 0x08017B68 GetListIndex */
#include "windows/window.h"

/* The entry at a row of the screen. */
u32 GetListIndex(const List *list, u32 row)
{
    u32 result;
    s16 index = (u16)(list->top_row + (s8)row);

    if (index < 0)
        return 0;
    if (index <= list->row_count - 1)
        result = (u16)index;
    else
        result = (u16)(list->row_count - 1);
    return result;
}
