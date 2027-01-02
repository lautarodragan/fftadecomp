/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08016344.c; SHA256 2836b65e3a48b1f3041b81236358f8f0e972376fb0a58635e3625e2f10b27321; upstream contributors; original notices retained; no additional license grant inferred. */
/* 0x08016344 DrawWindowBorder */
#include "windows/window.h"
#include "text/text_context.h"

/* tile: the first of eight tiles: corner, edge, both again for the second row, lower corner,
 * lower edge, scroll bar. The border is two rows high at the top. */
void DrawWindowBorder(u16 *tilemap, u8 width, u8 height, u16 flags,
                      u8 stride, u16 tile, u8 palette)
{
    u16 last_column;
    u16 last_row;
    u16 base;
    s32 i;

    if (width <= 1 || height <= 1)
        return;

    last_column = width - 1;
    last_row = (height - 1) * stride;
    base = tile + (palette << 12);

    if (flags & WINDOW_LEFT_CORNERS) {
        if (flags & WINDOW_JOINED_ABOVE) {
            tilemap[stride] = base + 0x804;
        } else {
            tilemap[0] = base;
            tilemap[stride] = base + 2;
        }
    } else {
        tilemap[0] = base + 1;
        tilemap[stride] = base + 3;
    }

    if (flags & WINDOW_RIGHT_CORNERS) {
        if (flags & WINDOW_JOINED_ABOVE) {
            (tilemap + last_column)[stride] = base + 0xc04;
        } else {
            tilemap[last_column] = base + 0x400;
            (tilemap + last_column)[stride] = base + 0x402;
        }
    } else {
        tilemap[last_column] = base + 1;
        (tilemap + last_column)[stride] = base + 3;
    }

    if (flags & WINDOW_JOINED_ABOVE) {
        for (i = 1; i < last_column; i++)
            (tilemap + i)[stride] = base + 0x805;
    } else {
        for (i = 1; i < last_column; i++) {
            tilemap[i] = base + 1;
            (tilemap + i)[stride] = base + 3;
        }
    }

    if (height > 2) {
        if (flags & WINDOW_LEFT_CORNERS)
            tilemap[last_row] = base + 4;
        else
            tilemap[last_row] = base + 5;

        if (flags & WINDOW_RIGHT_CORNERS)
            (tilemap + last_row)[last_column] = base + 0x404;
        else
            (tilemap + last_row)[last_column] = base + 5;

        for (i = 1; i < last_column; i++)
            (tilemap + last_row)[i] = base + 5;

        if (flags & WINDOW_SCROLL_BAR) {
            u16 offset;

            base = tile + 0xd000;
            offset = stride * 2;

            if (!(flags & WINDOW_LEFT_CORNERS) && (flags & WINDOW_RIGHT_CORNERS))
                offset += last_column;
            if (gTextContext.scroll_bar_height != 0 &&
                height > gTextContext.scroll_bar_height)
                height = gTextContext.scroll_bar_height;
            if (height != 0 && !(height & 1))
                height--;

            for (i = 2; i < height - 1; i += 2) {
                tilemap[offset] = base + 6;
                (tilemap + offset)[stride] = base + 7;
                offset += stride * 2;
            }
        }
    }
}
