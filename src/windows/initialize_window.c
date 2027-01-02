/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */
/* 0x08017424 InitializeWindow */
#include "windows/window.h"

/* x to height in tiles, with the border. */
void InitializeWindow(Window *window, u16 *tilemap, u16 *inner_tilemap, u8 x, u8 y, u8 width,
                      u8 height, u16 flags, u8 stride, u16 border_tile, u16 inner_tile, u8 palette)
{
    window->tilemap = tilemap;
    window->inner_tilemap = inner_tilemap;
    window->x = x;
    window->y = y;
    window->width = width;
    window->height = height;
    window->flags = flags;
    window->stride = stride;
    window->border_tile = border_tile;
    window->inner_tile = inner_tile;
    window->palette = palette;
    window->motion = 0;
    window->drawn_height = 0;
    window->drawn_width = 0;
    window->target_height = 0;
    window->target_width = 0;
    window->height_step = 0;
    window->width_step = 0;
    window->saved_tilemap = 0;
    window->saved_inner_tilemap = 0;
    window->second_label = 0;
    window->first_label = 0;
    window->state = 0;
}
