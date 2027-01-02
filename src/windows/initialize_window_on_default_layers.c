/* 0x08017490 InitializeWindowOnDefaultLayers */
#include "windows/window.h"
#include "text/text.h"

void InitializeWindowOnDefaultLayers(Window *window, u8 x, u8 y, u8 width, u8 height, u16 flags,
                                     u16 border_tile, u16 inner_tile, u8 palette)
{
    TextLayer *layer = &gBackground2;
    TextLayer *inner_layer = &gBackground3;
    u16 *tilemap = layer->tilemap;
    u16 *inner_tilemap = inner_layer->tilemap;
    u8 stride = 32;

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
