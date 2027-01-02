/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801B798.c
 * Original SHA-256: 996c9da65a48eae69ad53bf271043c71fd4c9b63ccbd6937255f515fdf3a2626
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801B798 ClearMapRectangle */
#include "map/map.h"

typedef struct TileRectangle {
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
} TileRectangle;

/* Only in RAM; then RequestMapRedraw. */
void ClearMapRectangle(const TileRectangle *rectangle, u8 back)
{
    u16 empty = gMapView.empty_tile;
    u16 *tiles = GetMapTilemap(back);
    u8 x;
    u8 y;

    for (y = rectangle->top; y < rectangle->bottom && y < MAP_TILES; y++) {
        for (x = rectangle->left; x < rectangle->right && x < MAP_TILES; x++) {
            u16 *tile = tiles + (y * MAP_TILES + x);

            *tile = empty;
        }
    }
}
