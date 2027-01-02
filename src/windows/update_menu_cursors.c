/* 0x08016234 UpdateMenuCursors */
#include "windows/window.h"

extern void UpdateListCursor(ListCursor *cursor);

void UpdateMenuCursors(Menu *menu)
{
    UpdateListCursor(&menu->cursor);
    UpdateListCursor(&menu->arrows);
}
