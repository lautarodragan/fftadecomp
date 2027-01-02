/* 0x08011CC4 SetDialogBackKeys */
#include "dialog/dialog.h"

void SetDialogBackKeys(u32 keys)
{
    gDialog->back_keys = keys;
}
