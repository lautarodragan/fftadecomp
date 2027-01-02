/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801E680.c
 * Original SHA-256: 75301209dc2aea306a7caf4b8d3e4ae8c120ed98fd92f7dc8ac3fcda97089975
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801E680 GetMapTilemapHeight */
#include "map/map.h"

u16 GetMapTilemapHeight(void)
{
    return gMapView.tilemap_height;
}
