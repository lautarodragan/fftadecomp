/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08012910.c
 * Original SHA-256: fa5ada7507797651caf3a098ac801046fd3323e8e7cfbe6f2f2abb96dd5e637c
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08012910 ReturnFromTextVariable */
#include "dialog/dialog.h"

/* The end of the text of an '@%' or '@r' code: back to the text with the code. */
u8 ReturnFromTextVariable(void)
{
    Dialog *dialog = gDialog;

    if (dialog->return_offset == 0)
        return 0;
    dialog->time += DIALOG_GLYPH_TIME;
    dialog->cursor = dialog->text + dialog->return_offset;
    dialog->return_offset = 0;
    return 1;
}
