/* 0x08017B48 GetListHeight */
#include "windows/window.h"

u8 GetListHeight(const List *list)
{
    return list->visible_rows << 1;
}
