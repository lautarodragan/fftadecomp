/* 0x08013434 SaveFullRowsBehindDialog */
#include "dialog/dialog.h"

u32 SaveFullRowsBehindDialog(void)
{
    Dialog *dialog = gDialog;

    {
        u32 options = DIALOG_SAVE_FULL_ROWS | dialog->options;

        dialog->options = options;
        return options;
    }
}
