/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801B848.c
 * Original SHA-256: eb1bca46c3eac18cfcb619820367259366b8f5b8b3a5ff006a6cfff63b4c7c50
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801B848 SetMapTile */
#include "map/map.h"

/* Only in RAM; then RequestMapRedraw. */
void SetMapTile(u8 back, u16 x, u16 y, u16 tile)
{
    u16 *tiles = GetMapTilemap(back);

    if (x < MAP_TILES && y < MAP_TILES) {
        tiles += y * MAP_TILES + x;
        *tiles = tile;
    }
}
