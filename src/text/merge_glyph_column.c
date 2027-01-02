/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/080139B8.c
 * Original SHA-256: 55ef863e063125bf45459bf38af07bc27d885acc036ddf4b4d3e0fa4eabbd1cf
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x080139B8 MergeGlyphColumn */
#include "text/text.h"

typedef unsigned long long u64;

/* A glyph that does not begin at a tile also fills part of the next column. */
void MergeGlyphColumn(TextPen *pen, int column, int glyph_column, int pixels)
{
    u32 *source = pen->glyph + glyph_column * 16;
    u32 *destination = pen->columns[0] + column;
    int shift = pixels * 4;
    int row = pen->offset_y;
    int count;

    if (row >= 0) {
        for (count = 0; count < 16 && row < 16; count++, row++)
            *(u64 *)(destination + row * 8) |= (u64)source[count] << shift;
    } else {
        row = -row;
        for (count = 0; count < 16 && row < 16; count++, row++)
            *(u64 *)(destination + count * 8) |= (u64)source[row] << shift;
    }
}
