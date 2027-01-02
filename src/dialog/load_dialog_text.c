/* Source: shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c, Parked/08011CD0/08011CD0.c. ASM-free upstream reuse for P0; ordinary exact credit0. */
#include "ffta/types.h"

// Target: [0x08011CD0, 0x08011D9C), 204 bytes, 96 instructions.
// Copy a prefix string into the window's text buffer, expand the table
// entry after it, then size the window and rewind its text cursor.

typedef struct {
    u8 unknown_00[0x11];
    u8 height;
    u8 unknown_12[8];
    u8 base_width;
    u8 unknown_1b[0x25];
    u8 cursor;
    u8 unknown_41[0x2bf];
    u8 *pixels;
    u8 *current_pixels;
    u8 *current_data;
    u8 text[0x200];
    u8 scratch[0];
} WindowObject;

extern WindowObject *gDialog;
extern u16 LoadText(u8 *destination, const u8 *table, u8 *workspace,
                         u16 index, u8 *status, u8 *mode);
extern u16 MeasureTextBlockWidth(const u8 *text, u8 mode);

void LoadDialogText(const u8 *table, const u8 *prefix, u16 entry)
{
    u8 length = 0;
    u8 lines;
    const u8 *p;

    if (prefix) {
        for (p = prefix; *p; p++)
            gDialog->text[length++] = *p;
    }
    LoadText(&gDialog->text[length], table,
                  gDialog->scratch, entry, 0, &lines);
    if (gDialog->base_width == 0)
        gDialog->base_width = MeasureTextBlockWidth(gDialog->text, 1) >> 3;
    if (gDialog->height == 0 || gDialog->height < lines * 2)
        gDialog->height = lines * 2;
    gDialog->current_data = gDialog->text;
    gDialog->current_pixels = gDialog->pixels;
    gDialog->cursor = 0;
}
