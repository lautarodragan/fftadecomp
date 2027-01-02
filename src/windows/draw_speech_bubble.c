/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080165C4.c; SHA256 b29436015551eb47745ec38d13ca0a7e8ac02a677d117dfb73a0fd383da78d16; upstream contributors; original notices retained; no additional license grant inferred. */
/* 0x080165C4 DrawSpeechBubble */
#include "windows/window.h"

extern const s8 gBubbleEndTiles[][4];

/* Only with height 8. The last four columns have the pointed end, from a table: a tile, -1 for
 * the inside, -2 for nothing. The lower half is the upper one turned over. */
void DrawSpeechBubble(void *tilemap, u8 width, u8 height, u16 flags,
                      u8 stride, u16 border_tile, u16 inner_tile, u8 palette)
{
    u16 *buffer;
    u16 tile;
    u16 offset;
    u16 position;
    s32 first;
    s32 last;
    s32 y;
    s32 i;
    s32 x;

    if (height != 8)
        return;

    buffer = tilemap;
    if (width > 4) {
        offset = 0;
        if (flags & WINDOW_BUBBLE_LEFT) {
            first = 4;
            last = width;
        } else {
            first = 0;
            last = width - 4;
        }
        for (y = 0; y < height; y++) {
            if (y == 0)
                tile = border_tile + (palette << 12);
            else if (y == height - 1)
                tile = border_tile + (palette << 12) + 0x800;
            else
                tile = inner_tile + (palette << 12);
            for (i = first; i < last; i++)
                (buffer + i)[offset] = tile;
            offset += stride;
        }
    }

    tile = border_tile + (palette << 12);
    if (flags & WINDOW_BUBBLE_LEFT) {
        i = width;
        if (width > 4)
            i = 4;
        position = 0;
        tile += 0x400;
        for (y = 0; y < height; y++) {
            for (x = 0; x < i; x++) {
                s32 value;

                if (y <= 3)
                    value = gBubbleEndTiles[y][x];
                else
                    value = gBubbleEndTiles[height - 1 - y][x];
                if (value >= 0) {
                    s32 result = tile + value;

                    if (y > 3)
                        result += 0x800;
                    (buffer + position)[x] = result;
                } else if (value == -1) {
                    (buffer + position)[x] = inner_tile + (palette << 12);
                }
            }
            position += stride;
        }
    } else {
        if (width > 4) {
            i = 3;
            position = width - 4;
        } else {
            i = width - 1;
            position = 0;
        }
        for (y = 0; y < height; y++) {
            for (x = 0; x < i + 1; x++) {
                s32 value;

                if (y <= 3)
                    value = gBubbleEndTiles[y][x];
                else
                    value = gBubbleEndTiles[height - 1 - y][x];
                if (value >= 0) {
                    s32 result = tile + value;

                    if (y > 3)
                        result += 0x800;
                    (buffer + position)[i - x] = result;
                } else if (value == -1) {
                    (buffer + position)[i - x] = inner_tile + (palette << 12);
                }
            }
            position += stride;
        }
    }
}
