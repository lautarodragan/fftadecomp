/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801B814.c
 * Original SHA-256: f4757ad4e3030380b635a481f141e4d09cc6371b121fb743b6b87f34518b644d
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801B814 GetMapTile */
#include "map/map.h"

/* x and y in tiles. Outside: 0xFFFF. */
u16 GetMapTile(u8 back, u16 x, u16 y)
{
    u16 *tiles = GetMapTilemap(back);

    if (x >= MAP_TILES || y >= MAP_TILES)
        return 0xFFFF;
    tiles += y * MAP_TILES + x;
    return *tiles;
}
