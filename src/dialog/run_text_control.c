/* 0x080120F0 RunTextControl */
#include "dialog/dialog.h"
#include "game/state.h"
#include "text/text_context.h"

extern const s8 gSpeechLineOffsets[];
extern void MoveTextPenToNextLine(TextPen *pen, s8 offset_y);
extern void (*const gClearBytes)(void *destination, u32 size);
extern void PlaySound(u32 number);
extern u8 *FindTextControl(u8 *text, u8 code);
extern u16 DrawChoiceText(TextPen *pen, void *tiles, const u8 *text, u8 color, u8 width);

enum {
    FIRST_TEXT_SOUND = 147,
    SCENE_VALUE_PAGE_FRAMES = 0x144     /* how long a page stays after @k */
};

/* Runs the code at gDialog->cursor. Returns 1 when the text has to wait. */
u8 RunTextControl(void)
{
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
        gDialog->time += DIALOG_GLYPH_TIME;
        gDialog->cursor += 2;
        break;
    case TEXT_SPACE:
        MoveTextPen(&gDialog->pen, TEXT_SPACE_WIDTH);
        gDialog->cursor += 2;
        break;
    case TEXT_CLEAR: {
        s32 i;

        gDialog->page++;
        if (!IsMissionDialog(gDialog->kind)) {
            for (i = 0; i < gDialog->height >> 1; i++)
                ClearTextTiles(gDialog->text_tiles + i * gDialog->text_width * 64,
                               gDialog->text_width * 2);
        }
        gDialog->line_tiles = gDialog->text_tiles;
        gDialog->line = 0;
        if (IsSpeechDialog(gDialog->kind))
            PlaceTextPenWithOffset(&gDialog->pen, gDialog->line_tiles, gDialog->text_width, 1);
        else
            PlaceTextPen(&gDialog->pen, gDialog->line_tiles);
        if (IsSpeechOrNoticeDialog(gDialog->kind))
            SetTextPenColor(&gDialog->pen, TEXT_COLOR_ON_LIGHT);
        gDialog->cursor += 2;
        /* The pages of a mission keep the title, their first line. */
        if (*gDialog->cursor && IsMissionDialog(gDialog->kind)) {
            gDialog->line_tiles += gDialog->text_width * 64;
            gDialog->line++;
            PlaceTextPen(&gDialog->pen, gDialog->line_tiles);
            gDialog->cursor = FindTextControl(gDialog->cursor, TEXT_NEW_LINE) + 2;
        }
        break;
    }
    case TEXT_FAST:
        gDialog->silent = 1;
        gDialog->speed = DIALOG_SPEED_FAST;
        gDialog->time += 0x1000;
        gDialog->cursor += 2;
        break;
    case TEXT_SLOW:
        gDialog->speed = DIALOG_SPEED_NORMAL;
        gDialog->time = DIALOG_GLYPH_TIME;
        gDialog->cursor += 2;
        break;
    case TEXT_WAIT_LAST:
    case TEXT_WAIT:
        gDialog->time = 0x80;
        if (gGame.settings.message_speed == MESSAGE_SPEED_FAST)
            gDialog->time = 0x1000;
        gDialog->next_state = DIALOG_PRINT;
        if (gDialog->automatic) {
            gDialog->timer = *(u16 *)&gGame.scene_values[SCENE_VALUE_PAGE_FRAMES];
            gDialog->confirm_keys = 0;
            gDialog->state = DIALOG_WAIT_FRAMES;
        } else {
            if (IsNoticeDialog(gDialog->kind))
                gDialog->timer = 10;
            if (gDialog->cursor[1] == TEXT_WAIT_LAST)
                gDialog->options &= 0xFFFF & ~DIALOG_SHOW_ARROW;
            else
                gDialog->options |= DIALOG_SHOW_ARROW;
            if (gDialog->options & DIALOG_SHOW_ARROW) {
                u8 width = GetWindowWidthForText(gDialog->width, gDialog->window_flags);
                s32 last_row;

                gDialog->arrow_x = width * 4 + gDialog->x * 8;
                last_row = gDialog->height - 1;
                gDialog->arrow_y = (gDialog->y + last_row) * 8;
                gDialog->arrow_phase = 0;
            }
            gTextContext.confirmed_with_select = 0;
            gDialog->state = DIALOG_WAIT_FOR_BUTTON;
        }
        gDialog->cursor += 2;
        return 1;
    case TEXT_WAIT_FOR_CALLER:
        gDialog->waiting_for_caller = 1;
        gDialog->next_state = DIALOG_PRINT;
        gDialog->state = DIALOG_WAIT_FOR_CALLER;
        gDialog->cursor += 2;
        return 1;
    case TEXT_AUTO:
        gDialog->automatic = 1;
        gDialog->confirm_keys = 0;
        gDialog->time += DIALOG_GLYPH_TIME;
        gDialog->cursor += 2;
        break;
    case TEXT_ALIGN_RIGHT: {
        s16 width = MeasureTextWidth(gDialog->cursor + 2);

        MoveTextPen(&gDialog->pen, gDialog->text_width * 8 - width);
        gDialog->time += DIALOG_GLYPH_TIME;
        gDialog->cursor += 2;
        break;
    }
    case TEXT_CHOICE: {
        u8 color;
        u16 length;
        u8 look;
        s32 row;
        s32 line_row;

        gDialog->timer = 10;
        color = IsSpeechOrNoticeDialog(gDialog->kind) ? TEXT_COLOR_ON_LIGHT : TEXT_COLOR_NORMAL;
        length = DrawChoiceText(&gDialog->pen, gDialog->pen.tiles, gDialog->cursor, color,
                                gDialog->text_width);
        gDialog->choice_vertical = 0;
        look = gDialog->cursor[2];
        if (!(look & 0xF0))
            gDialog->choice_vertical = 1;
        gDialog->choice = (look & 0x0F) != 0;
        if (!gDialog->choice_vertical)
            gDialog->choice_width = MeasureTextWidth(gDialog->cursor + 3);
        gDialog->options |= DIALOG_SHOW_ARROW;
        gDialog->arrow_phase = 0;
        gDialog->arrow_x = (gDialog->x + 1) * 8 + 3;
        row = gDialog->y;
        line_row = 2 * gDialog->line + 1;
        gDialog->arrow_y = (row + line_row) * 8 + 4;
        if (IsSpeechDialog(gDialog->kind)) {
            gDialog->arrow_x += 16;
            if ((gDialog->options & DIALOG_PORTRAIT_VISIBLE)
                && !(gDialog->window_flags & WINDOW_BUBBLE_LEFT))
                gDialog->arrow_x += 40;
            gDialog->arrow_y += gSpeechLineOffsets[gDialog->line];
        }
        if (!(gDialog->window_flags & (WINDOW_NOTICE | WINDOW_CAPTION | WINDOW_BUBBLE)))
            gDialog->arrow_y += 8;
        gDialog->next_state = DIALOG_PRINT;
        gDialog->state = DIALOG_CHOOSE;
        gDialog->cursor += length;
        return 1;
    }
    case TEXT_COLOR: {
        u8 color = gDialog->cursor[2];

        if (IsSpeechDialog(gDialog->kind)) {
            if (!color)
                color = TEXT_COLOR_ON_LIGHT;
            else
                color = TEXT_COLOR_NORMAL;
        }
        SetTextPenColor(&gDialog->pen, color);
        gDialog->time += DIALOG_GLYPH_TIME;
        gDialog->cursor += 3;
        break;
    }
    case TEXT_VARIABLE: {
        u8 skipped;

        gClearBytes(gDialog->variable_text, sizeof(gDialog->variable_text));
        skipped = WriteTextVariable(gDialog->variable_text, gDialog->cursor[2]);
        gDialog->cursor += 3;
        gDialog->return_offset = gDialog->cursor - gDialog->text + skipped;
        gDialog->cursor = gDialog->variable_text;
        gDialog->time += DIALOG_GLYPH_TIME;
        break;
    }
    case TEXT_ICON:
        DrawTextIcon(gDialog->cursor[2], &gDialog->pen, gDialog->layer, gDialog->text_width,
                     gDialog->x, gDialog->y, gDialog->tile, gDialog->window_flags);
        gDialog->time += DIALOG_GLYPH_TIME;
        gDialog->cursor += 3;
        break;
    case TEXT_PAUSE:
        gDialog->time = 0x80;
        if (gGame.settings.message_speed == MESSAGE_SPEED_FAST)
            gDialog->time = 0x1000;
        gDialog->timer = gDialog->cursor[2];
        gDialog->next_state = DIALOG_PRINT;
        gDialog->state = DIALOG_WAIT_FRAMES;
        gDialog->cursor += 3;
        return 1;
    case TEXT_CHARACTER_NAME:
        gClearBytes(gDialog->variable_text, sizeof(gDialog->variable_text));
        WriteCharacterName(gDialog->variable_text, gDialog->cursor[2]);
        gDialog->cursor += 3;
        gDialog->return_offset = gDialog->cursor - gDialog->text;
        gDialog->cursor = gDialog->variable_text;
        gDialog->time += DIALOG_GLYPH_TIME;
        break;
    case TEXT_MOVE_LEFT:
    case TEXT_MOVE_RIGHT: {
        u16 pixels = gDialog->cursor[2];

        if (gDialog->cursor[1] == TEXT_MOVE_LEFT)
            pixels = -pixels;
        gDialog->time += DIALOG_GLYPH_TIME;
        MoveTextPen(&gDialog->pen, pixels);
        gDialog->cursor += 3;
        break;
    }
    case TEXT_SOUND:
        if (gDialog->cursor[2])
            PlaySound(gDialog->cursor[2] + FIRST_TEXT_SOUND);
        gDialog->silent = 1;
        gDialog->cursor += 3;
        break;
    }
    return 0;
}
