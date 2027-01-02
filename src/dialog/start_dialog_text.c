/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08012A98.c
 * Original SHA-256: faaf0cf48a686ff38b92b0c51c1d808bbe3824c0d12b4e691382b1406ec1d5f5
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08012A98 StartDialogText */
#include "dialog/dialog.h"

extern void PlaceMissionTextTiles(u16 *tilemap, u8 x, u8 y, u8 width, u8 lines, u8 stride,
                                  u16 tile, u8 palette);

/* After the window opened: clears the tiles and shows them on the screen. */
void StartDialogText(void)
{
    u8 x;
    s32 i;
    u32 palette;
    u8 margin;

    if (IsSpeechDialog(gDialog->kind)) {
        PlaceTextPenWithOffset(&gDialog->pen, gDialog->line_tiles, gDialog->text_width, 1);
    } else {
        PlaceTextPen(&gDialog->pen, gDialog->line_tiles);
    }
    if (IsSpeechOrNoticeDialog(gDialog->kind))
        SetTextPenColor(&gDialog->pen, TEXT_COLOR_ON_LIGHT);
    if (gDialog->portrait_side != 0 || (gDialog->window_flags & WINDOW_BUBBLE_LEFT)) {
        if (gDialog->portrait_side & DIALOG_PORTRAIT_LEFT)
            x = gDialog->x + 8;
        else
            x = gDialog->x + 3;
    } else {
        x = gDialog->x + 1;
    }
    for (i = 0; i < gDialog->height / 2; i++) {
        ClearTextTiles(gDialog->text_tiles + i * gDialog->text_width * 64,
                       gDialog->text_width * 2);
    }
    palette = IsSpeechOrNoticeDialog(gDialog->kind) ? 11 : 12;
    margin = (gDialog->window_flags & (WINDOW_LEFT_CORNERS | WINDOW_RIGHT_CORNERS)) ? 2 : 1;
    if (!IsMissionDialog(gDialog->kind)) {
        Dialog *dialog = gDialog;

        PlaceTextTiles(dialog->layer->tilemap, x, (u8)(margin + dialog->y), dialog->text_width,
                       dialog->height / 2, 32, dialog->tile, palette);
    } else {
        Dialog *dialog = gDialog;

        PlaceMissionTextTiles(dialog->layer->tilemap, x, (u8)(margin + dialog->y),
                              dialog->text_width, dialog->height / 2, 32, dialog->tile, palette);
    }
}
