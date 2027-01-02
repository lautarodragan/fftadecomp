/* 0x08015D58 InitializeMenuCursors */
#include "windows/window.h"

extern void InitializeListCursor(ListCursor *cursor, List *list,
                                 void (*draw)(ListCursor *cursor), u32 flags);
extern void InitializeScrollArrows(ListCursor *arrows, List *list,
                                   void (*draw)(ListCursor *arrows), u32 flags);

/* Use DrawListCursor and DrawScrollArrows, or 0 for no cursor. */
void InitializeMenuCursors(Menu *menu, void (*draw_cursor)(ListCursor *cursor),
                           void (*draw_arrows)(ListCursor *arrows))
{
    List *list = &menu->list;
    u32 flags = LIST_CURSOR_DRAWN | LIST_CURSOR_ANIMATED;

    if (menu->window.flags & WINDOW_SCROLL_BAR)
        flags = LIST_CURSOR_DRAWN | LIST_CURSOR_ANIMATED | LIST_CURSOR_MARK;
    if ((menu->window.flags & (WINDOW_LEFT_CORNERS | WINDOW_RIGHT_CORNERS)) == WINDOW_RIGHT_CORNERS)
        flags |= LIST_CURSOR_RIGHT;
    InitializeListCursor(&menu->cursor, list, draw_cursor, flags);

    flags = (menu->window.flags & WINDOW_NO_SIDE_MARGINS) ? 0x31 : 0;
    InitializeScrollArrows(&menu->arrows, list, draw_arrows, flags);
}
