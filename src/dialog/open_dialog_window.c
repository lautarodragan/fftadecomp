/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08011EBC.c
 * Original SHA-256: e9b8f2eebadb5a2577a5f440932c4f37929cedc37e4d6a3865e0b2d71d4976a1
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08011EBC OpenDialogWindow */
#include "dialog/dialog.h"

extern u8 gWindowLabelTiles[] __asm__("data_02004EB0");
extern void PlaySound(u32 number);
extern u8 StartVBlankJob(u8 (*callback)(void), u32 argument);
extern u8 UpdateDialogWindow(void);
extern void LoadDialogPortrait(void);

enum { SOUND_NOTICE = 0x70 };

void OpenDialogWindow(void)
{
    Dialog *dialog = gDialog;
    Window *window = &dialog->window;
    u8 width_margin = (dialog->window_flags & WINDOW_BUBBLE) ? 3 : 2;
    u8 height_margin = (dialog->window_flags & (WINDOW_LEFT_CORNERS | WINDOW_RIGHT_CORNERS)) ? 3 : 2;

    InitializeWindow(window, dialog->layer->tilemap, dialog->inner_layer->tilemap,
                     dialog->x, dialog->y,
                     (u8)(width_margin + dialog->width),
                     (u8)(height_margin + dialog->height),
                     dialog->window_flags, 0x20, dialog->border_tile,
                     dialog->inner_tile, dialog->palette);
    if (gDialog->options & DIALOG_SAVE_BACKGROUND) {
        if (gDialog->options & DIALOG_SAVE_FULL_ROWS)
            window->state |= WINDOW_SAVED_FULL_ROWS;
        SaveWindowBackground(window, gDialog->saved_background);
    }
    if ((gDialog->window_flags & WINDOW_BUBBLE) || IsNoticeDialog(gDialog->kind))
        window->state |= WINDOW_SILENT;
    if (gDialog->options & (DIALOG_LABEL_1 | DIALOG_LABEL_2 | DIALOG_LABEL_27 | DIALOG_LABEL_24)) {
        u8 label = 1;

        if (gDialog->options & DIALOG_LABEL_24)
            label = 24;
        else if (gDialog->options & DIALOG_LABEL_27)
            label = 27;
        else if (gDialog->options & DIALOG_LABEL_2)
            label = 2;
        SetWindowLabels(window, label, 0);
        LoadWindowLabel(window, gWindowLabelTiles, 1);
    }
    if (IsNoticeDialog(gDialog->kind))
        PlaySound(SOUND_NOTICE);
    OpenWindow(window, gDialog->motion);
    if (gDialog->portrait_side != 0)
        LoadDialogPortrait();
    gDialog->callback_slot = StartVBlankJob(UpdateDialogWindow, 0);
}
