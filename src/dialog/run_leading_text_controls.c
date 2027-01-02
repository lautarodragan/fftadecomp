/* 0x08012D3C RunLeadingTextControls */
#include "dialog/dialog.h"

extern const s8 gSpeechLineOffsets[];
extern void MoveTextPenToNextLine(TextPen *pen, s8 offset_y);

/* Before the window opens. Stops at the first code that prints or waits. */
void RunLeadingTextControls(void)
{
    while (gDialog->cursor[0] == TEXT_CODE) {
        switch (gDialog->cursor[1]) {
        case TEXT_NEW_LINE:
            gDialog->line_tiles += gDialog->text_width * 64;
            gDialog->line++;
            if (IsSpeechDialog(gDialog->kind))
                MoveTextPenToNextLine(&gDialog->pen, gSpeechLineOffsets[gDialog->line]);
            else
                PlaceTextPen(&gDialog->pen, gDialog->line_tiles);
            if (IsSpeechOrNoticeDialog(gDialog->kind))
                SetTextPenColor(&gDialog->pen, TEXT_COLOR_ON_LIGHT);
            gDialog->cursor += 2;
            break;
        case TEXT_FAST:
            gDialog->speed = DIALOG_SPEED_FAST;
            gDialog->time = 0x1000;
            gDialog->cursor += 2;
            break;
        case TEXT_SLOW:
            gDialog->speed = DIALOG_SPEED_NORMAL;
            gDialog->time = 0x100;
            gDialog->cursor += 2;
            break;
        case TEXT_AUTO:
            gDialog->automatic = 1;
            gDialog->confirm_keys = 0;
            gDialog->cursor += 2;
            break;
        case TEXT_COLOR:
            SetTextPenColor(&gDialog->pen, gDialog->cursor[2]);
            gDialog->cursor += 3;
            break;
        case TEXT_MOVE_LEFT:
            MoveTextPen(&gDialog->pen, -gDialog->cursor[2]);
            gDialog->cursor += 3;
            break;
        case TEXT_MOVE_RIGHT:
            MoveTextPen(&gDialog->pen, gDialog->cursor[2]);
            gDialog->cursor += 3;
            break;
        case TEXT_FORMAT_F:
            gDialog->cursor += 4;
            break;
        default:
            return;
        }
    }
}
