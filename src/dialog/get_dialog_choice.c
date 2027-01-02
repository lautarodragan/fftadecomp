/* 0x08013380 GetDialogChoice */
#include "dialog/dialog.h"

extern u32 ReadSaveByte(u32 index);

enum { SAVE_BYTE_DIALOG_CHOICE = 0x13 };

/* 0: the first answer, 1: the second, -1: B. */
int GetDialogChoice(void)
{
    return (s8)ReadSaveByte(SAVE_BYTE_DIALOG_CHOICE);
}
