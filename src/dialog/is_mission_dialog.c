/* 0x08018470 IsMissionDialog */
#include "dialog/dialog.h"

u8 IsMissionDialog(u8 kind)
{
    u32 result = 0;

    if (kind == DIALOG_MISSION_PAGE)
        result = 1;
    return result;
}
