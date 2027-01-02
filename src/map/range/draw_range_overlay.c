/* 0x0801D818 DrawRangeOverlay */
#include "map/map.h"

void DrawRangeOverlay(void)
{
    MapTilemapLayout layout;
    RangeOverlay *range = &gRangeOverlay;

    layout.tilemap_size = 0;
    layout.tilemap_bytes = 0x800;
    layout.tilemap_width = 256;
    layout.tilemap_height = 256;
    layout.front_background = 1;
    layout.back_background = 0;
    layout.origin_x = range->x;
    layout.origin_y = range->y;
    layout.empty_tile = range->empty_tile;
    DrawMapTilemapByDma(&layout, range->front_vram, range->back_vram, range->tilemaps,
                        range->tilemaps + 0x2000, 1);
    MAP_VIEW_OF(range)->flags &= 0xFFFF & ~MAP_REDRAW_RANGE;
}
