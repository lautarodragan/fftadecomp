/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08011B30.c
 * Original SHA-256: c86a48c407ff63184dc9ea1a4100825eb5ea828dc5e6f37490604f5d51b268d1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08011B30 ChangeDialogText */
#include "dialog/dialog.h"

extern void PlaceMissionTextTiles(u16 *tilemap, u8 x, u8 y, u8 width, u8 lines, u8 stride,
                                  u16 tile, u8 palette);

/* The dialog keeps its window. */
void ChangeDialogText(u8 kind, u16 entry)
{
    const u8 *table;
    u16 tiles_per_line = gDialog->text_width * 2;
    u8 margin;
    s32 i;

    table = SetUpDialogKindForChange(gDialog, kind, &entry);
    gDialog->text[0] = TEXT_CODE;
    gDialog->text[1] = TEXT_CLEAR;
    LoadText(&gDialog->text[2], table, gDialog->workspace, entry, 0, 0);
    gDialog->cursor = gDialog->text;
    margin = (gDialog->window_flags & (WINDOW_LEFT_CORNERS | WINDOW_RIGHT_CORNERS)) ? 2 : 1;
    if (IsSpeechDialog(gDialog->kind) || IsNoticeDialog(gDialog->kind)) {
        gDialog->state = DIALOG_START_TEXT;
    } else if (IsMissionDialog(gDialog->kind)) {
        Dialog *dialog;

        for (i = 1; i < (gDialog->height >> 1); i++)
            ClearTextTiles(gDialog->text_tiles + i * gDialog->text_width * 64, tiles_per_line);
        dialog = gDialog;
        PlaceMissionTextTiles(dialog->layer->tilemap, dialog->x + 1, dialog->y + margin,
                              dialog->text_width, dialog->height >> 1, 0x20, dialog->tile, 12);
    }
    gDialog->page = 0;
}
