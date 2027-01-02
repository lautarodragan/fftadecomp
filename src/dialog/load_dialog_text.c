/* Source: shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c, Parked/08011CD0/08011CD0.c. ASM-free upstream reuse for P0; ordinary exact credit0. */
/* 0x08011CD0 LoadDialogText */
#include "dialog/dialog.h"

/* Writes prefix, a few codes from SetUpDialogKind, and the entry of the table. Change
 * gDialog->text here to change or add to any dialog. */
void LoadDialogText(const u8 *table, const u8 *prefix, u16 entry)
{
    u8 length = 0;
    u8 lines;
    const u8 *p;

    if (prefix) {
        for (p = prefix; *p; p++)
            gDialog->text[length++] = *p;
    }
    LoadText(&gDialog->text[length], table, gDialog->workspace, entry, 0, &lines);
    if (gDialog->text_width == 0)
        gDialog->text_width = MeasureTextBlockWidth(gDialog->text, 1) >> 3;
    if (gDialog->height == 0 || gDialog->height < lines * 2)
        gDialog->height = lines * 2;
    gDialog->cursor = gDialog->text;
    gDialog->line_tiles = gDialog->text_tiles;
    gDialog->line = 0;
}
