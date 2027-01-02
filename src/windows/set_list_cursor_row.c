/* 0x08017FB0 SetListCursorRow */
#include "windows/window.h"

void SetListCursorRow(ListCursor *cursor, u32 row_arg)
{
    u32 row = (u8)row_arg;

    cursor->row = row;
    cursor->row_y = row << 4;
}
