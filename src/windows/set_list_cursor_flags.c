/* 0x08017D18 SetListCursorFlags */
#include "windows/window.h"

extern u16 GetListCursorX(const ListCursor *cursor);

enum { FIRST_PHASE_OF_STILL_HAND = 17 };

/* LIST_CURSOR_DRAWN | LIST_CURSOR_ANIMATED: the hand moves. Only drawn: it stands still,
 * for a menu with another one in front. 0: none. Whether it is a mark, and at the right,
 * stays as it was. */
void SetListCursorFlags(ListCursor *cursor, u8 flags)
{
    u32 old_kind = cursor->flags & (LIST_CURSOR_ANIMATED | LIST_CURSOR_MARK);
    u8 was_right = cursor->flags & LIST_CURSOR_RIGHT;

    cursor->flags = flags;
    if (!(old_kind & flags) && cursor->data) {
        if ((flags & LIST_CURSOR_DRAWN) && (was_right & LIST_CURSOR_RIGHT))
            cursor->flags = flags | LIST_CURSOR_RIGHT;
        if ((old_kind & LIST_CURSOR_MARK) || (flags & LIST_CURSOR_MARK)) {
            cursor->phase = 0;
            cursor->timer = 0;
        } else {
            cursor->x = GetListCursorX(cursor) + 8;
            cursor->y = ((List *)cursor->data)->y * 8 + 4;
            cursor->phase = FIRST_PHASE_OF_STILL_HAND;
        }
    }
    if (cursor->flags & LIST_CURSOR_DRAWN) {
        if (old_kind & LIST_CURSOR_MARK)
            cursor->flags |= LIST_CURSOR_MARK;
        if (was_right)
            cursor->flags |= LIST_CURSOR_RIGHT;
    }
}
