/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801360C.c
 * Original SHA-256: b6717c30ba6e8eab3bc379453e4256982aceb552ad02fcdb3501e5f0f0469735
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801360C DrawGlyph */
#include "text/text.h"

extern s16 LoadGlyphInColor(void *destination, s16 glyph, u8 color);
extern void MergeGlyphColumn(TextPen *pen, s32 column, s32 glyph_column, s32 shift);
extern void WriteGlyphColumn(TextPen *pen, u32 column, u32 tile_column);
extern void CopyGlyphColumn(TextPen *pen, u32 destination, u32 source);
extern void ClearGlyphColumns(TextPen *pen, s32 first, s32 count);

/* Glyphs need not begin at a tile: the pen keeps the tile column in which it stands in
 * columns[0], and the column before in 6, for codes that move it back. */
void DrawGlyph(TextPen *pen, s32 glyph)
{
    s32 shift = pen->x & 7;
    s32 width = LoadGlyphInColor(pen->glyph, glyph, pen->color);
    s32 remaining = width;
    s32 column = 0;
    s32 end;

    if (shift == 0) {
        end = width;
        if (remaining > 0) {
            do {
                MergeGlyphColumn(pen, column, column, 0);
                WriteGlyphColumn(pen, column, column);
                remaining -= 8;
                if (remaining < 0)
                    break;
                column++;
            } while (remaining > 0);
        }
    } else {
        MergeGlyphColumn(pen, 0, 0, shift);
        WriteGlyphColumn(pen, 0, 0);
        {
            s32 after_first_column = width - 8;

            remaining = after_first_column + shift;
        }
        end = shift + width;
        if (remaining > 0) {
            column = 1;
            do {
                if (column <= 1)
                    MergeGlyphColumn(pen, column, column, shift);
                WriteGlyphColumn(pen, column, column);
                remaining -= 8;
                if (remaining < 0)
                    break;
                column++;
            } while (remaining > 0);
        }
    }

    shift = end;
    pen->x += width;
    pen->destination += (shift & 0xFFF8) * 8;
    if (column)
        CopyGlyphColumn(pen, 6, column - 1);
    else
        CopyGlyphColumn(pen, 6, 0);

    if ((shift & 7) == 0) {
        ClearGlyphColumns(pen, 0, 0);
    } else {
        CopyGlyphColumn(pen, 7, column);
        if (column) {
            CopyGlyphColumn(pen, 0, column);
            ClearGlyphColumns(pen, 1, column);
        }
    }
}
