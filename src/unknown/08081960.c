#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08081960.c; SHA256 ae711dea4758a02c5315f4b445e3353e31e3ab4482e8b8a12216e5613436e225; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete target [0x08081960, 0x080819EE): 142 bytes, 71 instructions.
 */

typedef struct {
    u8 unknown_00[0x0C];
    u16 *tiles;
    u8 unknown_10[5];
    u8 stride;
    u8 unknown_16;
    u8 rows;
    u8 unknown_18[4];
    u16 first_tile;
    u8 unknown_1E;
    u8 palette;
} TileWindow;

void func_08081960(TileWindow *window)
{
    u16 *row = window->tiles;
    u16 tile = (window->palette << 12) + window->first_tile;
    u16 border = window->first_tile;
    s32 remaining;
    s32 column;

    for (remaining = window->rows; remaining != 0; remaining--) {
        row[0] = border;
        row[1] = border + 1;
        row[window->stride] = border + 2;
        row[window->stride + 1] = border + 3;
        tile += 4;
        border += 0x26;
        for (column = 0; column < 17; column++) {
            u16 *cursor = &row[column + 2];

            cursor[0] = tile++;
            cursor[window->stride] = tile++;
        }
        row += window->stride * 2;
    }
}
