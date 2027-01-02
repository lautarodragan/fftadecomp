/* 0x08013404 SetDialogCallbacks */
#include "dialog/dialog.h"

void SetDialogCallbacks(void (*on_open)(void), void (*on_close)(void))
{
    Dialog *dialog = gDialog;

    dialog->on_open = on_open;
    dialog->on_close = on_close;
}
