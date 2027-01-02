/* 0x0801339C SetDialogConfirmKeys */
#include "dialog/dialog.h"

/* A always turns the page. */
void SetDialogConfirmKeys(u16 keys)
{
    gDialog->confirm_keys = keys | 1;
}
