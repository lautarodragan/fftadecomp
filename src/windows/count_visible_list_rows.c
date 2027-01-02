/* 0x08017B50 CountVisibleListRows */
#include "windows/window.h"

u32 CountVisibleListRows(const List *list)
{
    int count = list->row_count;
    int visible = list->visible_rows;

    if (visible > count)
        visible = count;
    return (u16)visible;
}
