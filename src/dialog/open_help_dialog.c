/* 0x08019A8C OpenHelpDialog */
#include "dialog/dialog.h"

extern void FindHelpText(u32 number, u8 *kind, u16 *entry);

void OpenHelpDialog(Dialog *dialog, u16 number, TextLayer *layer, TextLayer *inner_layer)
{
    u8 kind;
    u16 entry;

    FindHelpText(number, &kind, &entry);
    StartDialog(dialog, kind, entry, layer, inner_layer, 2, 2, 24, 4, 928);
    SetDialogConfirmKeys(2);
}
