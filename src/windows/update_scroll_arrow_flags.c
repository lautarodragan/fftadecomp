/* 0x08017E28 UpdateScrollArrowFlags */
#include "windows/window.h"

extern s16 GetLastListIndex(const List *list);

void UpdateScrollArrowFlags(ListCursor *arrows)
{
    List *list;
    u32 visible;

    if ((s16)((List *)arrows->data)->top_row != 0)
        arrows->flags |= LIST_CURSOR_MARK;
    else
        arrows->flags &= 0xFF & ~LIST_CURSOR_MARK;

    visible = CountVisibleListRows(arrows->data);
    list = arrows->data;
    if ((s16)list->top_row + (u16)visible - 1 == GetLastListIndex(list))
        arrows->flags &= 0xFF & ~LIST_CURSOR_RIGHT;
    else
        arrows->flags |= LIST_CURSOR_RIGHT;
}
