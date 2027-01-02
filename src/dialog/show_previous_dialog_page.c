/* 0x08012C30 ShowPreviousDialogPage */
#include "dialog/dialog.h"

extern u8 *FindTextPage(u8 *text, u8 page);

void ShowPreviousDialogPage(void)
{
    s32 i;

    if (gDialog->page == 0) {
        gDialog->cursor = gDialog->variable_text;
        gDialog->variable_text[0] = TEXT_CODE;
        gDialog->variable_text[1] = TEXT_CLEAR;
        gDialog->variable_text[2] = 0;
        return;
    }
    gDialog->cursor = FindTextPage(gDialog->text, --gDialog->page);
    gDialog->line_tiles = gDialog->text_tiles;
    gDialog->line = 0;
    gDialog->speed = DIALOG_SPEED_FAST;
    gDialog->time = DIALOG_TIME_MAX;
    if (IsSpeechDialog(gDialog->kind))
        PlaceTextPenWithOffset(&gDialog->pen, gDialog->line_tiles, gDialog->text_width, 1);
    else
        PlaceTextPen(&gDialog->pen, gDialog->line_tiles);
    if (IsSpeechOrNoticeDialog(gDialog->kind))
        SetTextPenColor(&gDialog->pen, TEXT_COLOR_ON_LIGHT);
    for (i = 0; i < gDialog->height >> 1; i++)
        ClearTextTiles(gDialog->text_tiles + i * gDialog->text_width * 64,
                       gDialog->text_width * 2);
}
