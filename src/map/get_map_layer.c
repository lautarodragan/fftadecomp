/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801E1B8.c
 * Original SHA-256: 948075de6cde183c0b981de4b15f951d25a4149b18636f81d82c89658d53e1f1
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801E1B8 GetMapLayer */
#include "map/map.h"

typedef struct MapLayer {
    u8 background;
    u8 tilemap_size;
    u8 priority;
    u8 unknown_03;
    u16 scroll_x;
    u16 scroll_y;
    void *tile_vram;
    void *tilemap_vram;
} MapLayer;

void GetMapLayer(u8 back, MapLayer *layer)
{
    if (back == 0) {
        layer->background = gMapView.front_background;
        layer->priority = gMapView.front_priority;
        layer->tilemap_vram = gMapView.front_vram;
    } else {
        layer->background = gMapView.back_background;
        layer->priority = gMapView.back_priority;
        layer->tilemap_vram = gMapView.back_vram;
    }
    layer->tilemap_size = gMapView.tilemap_size;
    layer->tile_vram = gMapView.tile_vram;
    layer->scroll_x = gMapView.camera_x - gMapView.origin_x;
    layer->scroll_y = gMapView.camera_y - gMapView.origin_y;
}
