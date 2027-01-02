/* 0x08017C68 UpdateListCursor */
#include "windows/window.h"

extern const s8 gListCursorSteps[];
extern const u8 gListMarkDurations[];

enum { CURSOR_STEPS = 48 };

/* Every frame. Also for the scroll arrows, which are not LIST_CURSOR_ANIMATED. */
void UpdateListCursor(ListCursor *cursor)
{
    if (cursor->draw == 0)
        return;
    if (cursor->flags & LIST_CURSOR_ANIMATED) {
        if (cursor->flags & LIST_CURSOR_MARK) {
            if (cursor->timer++ >= gListMarkDurations[cursor->phase]) {
                if (++cursor->phase > 2)
                    cursor->phase = 0;
                cursor->timer = 0;
            }
        } else {
            if (cursor->flags & LIST_CURSOR_RIGHT)
                cursor->x -= gListCursorSteps[cursor->phase++];
            else
                cursor->x += gListCursorSteps[cursor->phase++];
            cursor->phase %= CURSOR_STEPS;
        }
    }
    if (cursor->flags & LIST_CURSOR_DRAWN)
        cursor->draw(cursor);
}
