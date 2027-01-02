/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08018624.c
 * Original SHA-256: f011216492c754da490be28cdc5e04f7b121c6017de46d56c822e18f787aec11
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08018624 ShowCaption */
#include "text/caption.h"
#include "text/text_context.h"

extern void (*gCopyBytes[])(void *destination, const void *source, u32 size);

/* x, y and width in tiles; width 0 takes the one of the text. entry CAPTION_TEXT_ONLY: one
 * line in a bar; otherwise an entry of the table in a window. item and number fill in '@%06'
 * and '@%04'. */
void ShowCaption(u8 x, u8 y, u16 entry, u8 width, u16 item, const void *number)
{
    gTextContext.number_0c = item;
    gTextContext.value.name = number;
    gCaption->flags = 0;

    if (entry == CAPTION_TEXT_ONLY) {
        gCaption->lines = 1;
        gCopyBytes[0](gCaption->text, gCaption->texts, 0x80);
        if (width == 0)
            width = MeasureTextWidth(gCaption->text) >> 3;
    } else {
        gCaption->flags |= CAPTION_WINDOW;
        LoadText(gCaption->text, gCaption->texts, gCaption->text + 0x80, entry, 0,
                 &gCaption->lines);
        if (width == 0)
            width = MeasureTextBlockWidth(gCaption->text, 1) >> 3;
    }
    if (width & 1)
        width++;

    switch ((s8)x) {
    case -1:
        x = (28 - width) >> 1;
        break;
    case -2:
        x = 28 - width;
        break;
    }
    switch ((s8)y) {
    case -1:
        y = 9;
        break;
    case -2:
        y = 18;
        break;
    }
    gCaption->x = x;
    gCaption->y = y;
    gCaption->width = width;
    ClearTextTiles(gCaption->text_tiles, width * gCaption->lines * 2);
    if (!(gCaption->flags & CAPTION_WINDOW))
        DrawTextLine(&gCaption->pen, gCaption->text_tiles, gCaption->text, TEXT_COLOR_ON_LIGHT, 1);
    gCaption->state = CAPTION_OPEN_WINDOW;
}
