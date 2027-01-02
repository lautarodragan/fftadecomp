/* 0x08013428 SetDialogCursorTile */
#include "ffta/unsigned_types.h"
struct ActiveTextContextPrefix {u8 unknown[36];u16 value36;};
extern struct ActiveTextContextPrefix *gDialog;
void SetDialogCursorTile(u32);
void SetDialogCursorTile(u32 value)
{
    gDialog->value36=(u16)value;
}
