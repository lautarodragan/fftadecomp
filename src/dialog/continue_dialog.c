/* 0x08013364 ContinueDialog */
#include "dialog/dialog.h"

/* The text goes on after '@w', for which UpdateDialog returned 2. */
void ContinueDialog(void)
{
    Dialog *dialog = gDialog;

    if (dialog != 0)
        dialog->waiting_for_caller = 0;
}
