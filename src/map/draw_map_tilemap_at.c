/* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, Parked/0801B630/0801B630.c; original notices retained, no additional license grant. */
/* 0x0801B630 DrawMapTilemapAt */
#include "map/map.h"

extern u16 gScreenTilemapBytes[];
extern u16 gScreenTilemapWidths[];
extern u16 gScreenTilemapHeights[];

/* x and y: the corner in tiles. An address of 0 leaves that layer out. */
void DrawMapTilemapAt(u16 x, u16 y, u8 tilemap_size, void *front_vram, void *back_vram)
{
    MapTilemapLayout layout;
    u16 *front;

    layout.tilemap_size = tilemap_size;
    layout.tilemap_bytes = gScreenTilemapBytes[tilemap_size];
    layout.tilemap_width = gScreenTilemapWidths[tilemap_size];
    layout.tilemap_height = gScreenTilemapHeights[tilemap_size];
    layout.front_background = 0;
    layout.back_background = 0;
    if (front_vram == 0)
        layout.front_background = MAP_LAYER_ABSENT;
    if (back_vram == 0)
        layout.back_background = MAP_LAYER_ABSENT;
    layout.origin_x = x << 3;
    layout.origin_y = y << 3;
    layout.empty_tile = gMapView.empty_tile;
    front = GetMapTilemap(0);
    DrawMapTilemap(&layout, front_vram, back_vram, front, GetMapTilemap(1), 0);
}
