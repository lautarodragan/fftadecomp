/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801E700.c
 * Original SHA-256: 413aeff396381677c86cb673ecb638ed9ef994bc7d249934e9122063a590bde9
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801E700 GetMapTilemapOrigin */
#include "map/map.h"

void GetMapTilemapOrigin(u16 *x, u16 *y)
{
    *x = gMapView.origin_x;
    *y = gMapView.origin_y;
}
