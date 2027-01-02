/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08017618.c
 * Original SHA-256: eaa993227dab79c825f0a63ed3bae38d267a3e4f75551ce492ded6e5c3fdae76
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08017618 PlaceListTiles */
#include "windows/window.h"

/* The tiles of the texts are in order: the left icon, the columns of the text, the right
 * icon. */
void PlaceListTiles(List *list, u8 width)
{
    u16 *row = list->tilemap;
    u16 tile = (list->palette << 12) + list->tile;
    s32 start = (u16)(list->flags & LIST_LEFT_ICON) ? 2 : 0;
    s32 end = width;
    s32 rows;

    if (list->flags & LIST_RIGHT_ICON) {
        end -= 2;
    }
    for (rows = list->stored_rows; rows != 0; rows--) {
        s32 column;
        if (start) {
            row[0] = tile++;
            row[1] = tile++;
            row[list->inner_width] = tile++;
            row[list->inner_width + 1] = tile++;
        }
        for (column = start; column < end; column++) {
            u16 *destination = row + column;
            destination[0] = tile++;
            destination[list->inner_width] = tile++;
        }
        if (end != width) {
            u32 edge_address = end * sizeof(*row);
            u16 *edge;
            edge_address += (u32)row;
            edge = (u16 *)edge_address;
            edge[0] = tile++;
            edge[1] = tile++;
            edge[list->inner_width] = tile++;
            edge[list->inner_width + 1] = tile++;
        }
        row += list->inner_width * 2;
    }
}
