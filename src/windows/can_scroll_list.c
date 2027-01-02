/* 0x08017A90 CanScrollList */
#include "windows/window.h"

u8 CanScrollList(const List *list, u32 key_arg)
{
    u16 key = key_arg;

    switch (key) {
    case KEY_DOWN:
        if ((s16)list->top_row + list->visible_rows >= list->row_count)
            return 0;
        break;
    case KEY_UP:
        if ((s16)list->top_row == 0)
            return 0;
        break;
    }
    return 1;
}
