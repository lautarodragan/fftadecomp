/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801B73C.c
 * Original SHA-256: 47c8cebc6eb1fb1521f236cf79f9eb441ab4f34e59a5330a254c749eef6e885b
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801B73C FillMapRectangle */
#include "map/map.h"

struct TileRectangle {
    u8 left;
    u8 unknown_01;
    u8 top;
    u8 unknown_03;
    s16 right;
    s16 bottom;
};

struct TileMap {
    u16 tiles[MAP_TILES * MAP_TILES];
};

/* Only in RAM; then RequestMapRedraw. */
void FillMapRectangle(const struct TileRectangle *rectangle, u8 back, u16 tile)
{
    struct TileMap *map = GetMapTilemap(back);
    u8 y;
    u8 x;

    for (y = rectangle->top; y < rectangle->bottom && y < MAP_TILES; y++) {
        for (x = rectangle->left; x < rectangle->right && x < MAP_TILES; x++)
            map->tiles[y * MAP_TILES + x] = tile;
    }
}
