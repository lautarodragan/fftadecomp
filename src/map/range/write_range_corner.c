/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801CF10.c
 * Original SHA-256: d0d126a9357c9ae4d79bc700783caba9018d7caed615454000284ecb346a07af
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801CF10 WriteRangeCorner */
#include "map/map.h"

/* kind 0 removes the corner; then a neighbour of kind 1 or 2 gets its edge back. */
extern const u8 gCornerFirstTiles[][4][4] __asm__("data_081498D0");
extern const u8 gCornerTileSteps[] __asm__("data_081498F0");
extern const u16 gCornerFlips[][4][4] __asm__("data_08149890");

enum { TILE_FLIP_X = 0x400 };

/* corner: 0 towards column - 1, 1 row - 1, 2 row + 1, 3 column + 1. Cells of one kind and
 * height get no border between them. */
void WriteRangeCorner(u8 kind, u8 column, u8 row, u8 corner, u8 back, u16 first_tile,
                      u16 *tilemap)
{
    s32 has_neighbor = 0;
    s32 draw = 1;
    s32 removed = 0;
    u32 style = gMapView.range.style;
    u8 neighbor_column = column;
    u8 neighbor_row = row;
    u32 step;
    u16 flips;
    u16 flipped;
    u16 tile;
    s32 opposite;

    if (kind == 0)
        removed = 1;
    tile = first_tile + gCornerFirstTiles[removed][style][corner];
    step = gCornerTileSteps[style];
    flips = gCornerFlips[removed][style][corner];
    flipped = flips & TILE_FLIP_X;
    flipped = flipped != 0;
    tile |= flips;
    opposite = 0;
    switch (corner) {
    case 0:
        if (neighbor_column != 0) {
            has_neighbor = 1;
            neighbor_column--;
            opposite = 3;
        }
        break;
    case 1:
        if (neighbor_row != 0) {
            has_neighbor = 1;
            neighbor_row--;
            opposite = 2;
        }
        break;
    case 2:
        if (neighbor_row < 15) {
            has_neighbor = 1;
            neighbor_row++;
            opposite = 1;
        }
        break;
    case 3:
        if (neighbor_column < 15) {
            has_neighbor = 1;
            neighbor_column++;
        }
        break;
    }
    if (has_neighbor) {
        u8 neighbor = gMapView.range.corners[back][neighbor_row][neighbor_column];

        switch (opposite) {
        case 0:
            neighbor >>= 6;
            break;
        case 1:
            neighbor = (neighbor >> 4) & 3;
            break;
        case 2:
            neighbor = (neighbor >> 2) & 3;
            break;
        case 3:
            neighbor &= 3;
            break;
        }
        if (kind != 0) {
            if (neighbor != 0 &&
                GetCellHeight(column, row) == GetCellHeight(neighbor_column, neighbor_row)) {
                if (kind == neighbor)
                    tile += step;
                else
                    tile += 2 * step;
            }
        } else {
            if (neighbor == 0 ||
                GetCellHeight(column, row) != GetCellHeight(neighbor_column, neighbor_row))
                goto empty;
            if (neighbor == 2)
                tile += 3 * step;
        }
    } else if (kind == 0) {
        draw = 0;
    }
    if (draw) {
        if (flipped) {
            tilemap[0] = tile + 1;
            tilemap[1] = tile;
        } else {
            tilemap[0] = tile;
            tilemap[1] = tile + 1;
        }
        return;
    }
empty:
    tilemap[0] = gMapView.range.empty_tile;
    tilemap[1] = gMapView.range.empty_tile;
}
