/* 0x08017C28 InitializeListCursor */
#include "windows/window.h"

extern u16 GetListCursorX(const ListCursor *cursor);

/* draw: DrawListCursor. flags 0: drawn and animated. */
void InitializeListCursor(ListCursor *cursor, List *list, void (*draw)(ListCursor *cursor),
                          u32 flags_arg)
{
    u8 flags = flags_arg;

    cursor->draw = draw;
    cursor->data = list;
    cursor->row = 0;
    cursor->flags = flags == 0 ? LIST_CURSOR_DRAWN | LIST_CURSOR_ANIMATED : flags;
    cursor->phase = 0;
    cursor->row_y = 0;
    cursor->timer = 0;
    cursor->y = 0;
    cursor->x = 0;
    if (list != 0) {
        cursor->x = GetListCursorX(cursor);
        cursor->y = (((List *)cursor->data)->y << 3) + 4;
    }
}
