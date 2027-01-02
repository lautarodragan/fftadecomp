/* 0x08013428 SetDialogCursorTile */
#include "dialog/dialog.h"

void SetDialogCursorTile(u32 tile)
{
    gDialog->cursor_tile = (u16)tile;
}
