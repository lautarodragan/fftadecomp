/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801E098.c
 * Original SHA-256: d9c40bab4bd5d3496995185077a85a62e6b60b130ced3393afb26a2b4a1a7fcc
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x0801E098 SetMapTilemapSize */
#include "map/map.h"

extern const u16 gTilemapWidths[];
extern const u16 gTilemapHeights[];
extern const u16 gTilemapBytes[];

/* size: as in the control register of a background, 0 to 3. */
void SetMapTilemapSize(u8 size)
{
    gMapView.tilemap_size = size;
    gMapView.tilemap_width = gTilemapWidths[size];
    gMapView.tilemap_height = gTilemapHeights[size];
    gMapView.tilemap_bytes = gTilemapBytes[size];
    gMapView.margin_x = (gMapView.tilemap_width - 240) >> 1;
    gMapView.margin_y = (gMapView.tilemap_height - 160) >> 1;
}
