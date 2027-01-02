/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: Parked/0801B5D4/0801B5D4.c
 * Original SHA-256: 4b757486ec1b29dd4cfd50fb6f0b5db0999426fe75065f739a901d5e393ca288
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x0801B5D4 DrawMapTilemapWithLayout */
#include "map/map.h"

typedef struct {
    u8 front_background;
    u8 back_background;
    u8 tilemap_size;
    u8 unknown_03;
    u16 origin_x;
    u16 origin_y;
    u16 tilemap_bytes;
    u16 tilemap_width;
    u16 tilemap_height;
    u16 unknown_0e;
    void *front_vram;
    void *back_vram;
} TilemapRequest;

void DrawMapTilemapWithLayout(const TilemapRequest *request)
{
    MapTilemapLayout layout;
    void *front;

    layout.tilemap_size = request->tilemap_size;
    layout.tilemap_bytes = request->tilemap_bytes;
    layout.tilemap_width = request->tilemap_width;
    layout.tilemap_height = request->tilemap_height;
    layout.front_background = request->front_background;
    layout.back_background = request->back_background;
    layout.origin_x = request->origin_x;
    layout.origin_y = request->origin_y;
    layout.empty_tile = gMapView.empty_tile;
    front = GetMapTilemap(0);
    DrawMapTilemapByDma(&layout, request->front_vram, request->back_vram, front, GetMapTilemap(1),
                        1);
}
