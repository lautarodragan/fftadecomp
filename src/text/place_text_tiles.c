/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/080157A8.c
 * Original SHA-256: 8a79d670bbe941239e8ec27ab0188be6be02307170b499bcdcc22d25913ea04a
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x080157A8 PlaceTextTiles */
#include "text/text.h"

/* Each column of a line takes two tiles, upper and lower. */
void PlaceTextTiles(u16 *tilemap, u8 x, u8 y, u8 width, u8 lines, u8 stride, u16 tile,
                    u8 palette)
{
    u16 offset = y * stride + x;
    u16 *row = tilemap + offset;
    u16 entry;
    u16 line_stride;
    u16 remaining;
    u16 column;

    entry = tile + (palette << 12);
    line_stride = stride * 2;
    for (remaining = lines; remaining != 0; remaining--) {
        for (column = 0; column < width; column++) {
            row[column] = entry++;
            (row + stride)[column] = entry++;
        }
        row += line_stride;
    }
}
