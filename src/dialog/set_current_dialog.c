/* 0x08013390 SetCurrentDialog */
#include "dialog/dialog.h"

void *SetCurrentDialog(void *dialog)
{
    gDialog = dialog;
    return dialog;
}
