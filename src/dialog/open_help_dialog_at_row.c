/* 0x08019AE4 OpenHelpDialogAtRow */
#include "dialog/dialog.h"

extern void FindHelpText(u32 number, u8 *kind, u16 *entry);

void OpenHelpDialogAtRow(Dialog *dialog, u16 number, TextLayer *layer,
                         TextLayer *inner_layer, u16 y)
{
    u8 kind;
    u16 entry;

    FindHelpText(number, &kind, &entry);
    StartDialog(dialog, kind, entry, layer, inner_layer, 2, (s16)y, 24, 4, 928);
    SetDialogConfirmKeys(2);
}
