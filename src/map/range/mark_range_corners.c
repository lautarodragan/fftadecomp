/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801D130.c
 * Original SHA-256: dd8bd18a749666a3cc7b787c68d21a5bc815a552c6cf12e1c0f151521bdee19d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801D130 MarkRangeCorners */
#include "map/map.h"

typedef struct {
    s16 x;
    s16 y;
} CornerOffset;

typedef struct {
    CornerOffset corner[4];
} CornerOffsets;

/* In tiles and in pixels: left, top, bottom, right. */
extern const CornerOffsets gCornerTiles __asm__("data_081498F4");
extern const u8 gCornerTileSteps[] __asm__("data_081498F0");
extern void WriteRangeCorner(u8 kind, u8 column, u8 row, u8 corner, u8 back, u16 first_tile,
                             u16 *tilemap);

/* tile_x, tile_y: of the cell on the map. layers: 1 for each corner that goes to the back. */
void MarkRangeCorners(u8 column, u8 row, u8 tile_x, u8 tile_y, u8 *layers, u8 kind)
{
    RangeOverlay *range = &gRangeOverlay;
    CornerOffsets tiles = gCornerTiles;
    u8 corner;

    for (corner = 0; corner < 4; corner++) {
        s32 index;
        u16 tile;
        u8 step;
        u8 *tilemap;

        switch (corner) {
        case 0:
            index = column + row * 16 + (layers[corner] << 8);
            if ((range->corners[0][0][index] >> 6) == kind)
                continue;
            range->corners[0][0][index] = (range->corners[0][0][index] & 0x3F) | (kind << 6);
            break;
        case 1:
            index = column + row * 16 + (layers[corner] << 8);
            if (((range->corners[0][0][index] >> 4) & 3) == kind)
                continue;
            range->corners[0][0][index] = (range->corners[0][0][index] & 0xCF) | (kind << 4);
            break;
        case 2:
            index = column + row * 16 + (layers[corner] << 8);
            if (((range->corners[0][0][index] >> 2) & 3) == kind)
                continue;
            range->corners[0][0][index] = (range->corners[0][0][index] & 0xF3) | (kind << 2);
            break;
        case 3:
            index = column + row * 16 + (layers[corner] << 8);
            if ((range->corners[0][0][index] & 3) == kind)
                continue;
            range->corners[0][0][index] = (range->corners[0][0][index] & 0xFC) | kind;
            break;
        }

        tile = (range->palette << 12) | range->tile_offset;
        step = gCornerTileSteps[range->style];
        if (kind == 2)
            tile += step * 3;
        if (layers[corner] == 0)
            tilemap = range->tilemaps;
        else
            tilemap = range->tilemaps + 0x2000;
        tilemap += (tile_y + tiles.corner[corner].y) * 128;
        tilemap += (tile_x + tiles.corner[corner].x) * 2;
        WriteRangeCorner(kind, column, row, corner, layers[corner], tile, (u16 *)tilemap);
    }
}
