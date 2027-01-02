/* 0x08017BF4 GetListCursorX */
#include "windows/window.h"

/* Pixels. With LIST_CURSOR_RIGHT at the right side of the list. */
u16 GetListCursorX(const ListCursor *cursor)
{
    List *list = cursor->data;
    u8 width;

    if (!list)
        return 0;
    if (cursor->flags & LIST_CURSOR_RIGHT)
        width = list->inner_width + 1;
    else
        width = 0;
    return (u16)((((List *)cursor->data)->x + width - 3) * 8);
}
