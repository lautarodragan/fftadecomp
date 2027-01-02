/* 0x080172F0 UpdateCaptionBar */
#include "windows/window.h"

extern void DrawCaptionBarEdges(u16 *tilemap, u8 width, u8 height, u8 stride);

u32 UpdateCaptionBar(Window *window)
{
    u16 width;
    u16 height;
    u16 offset;
    u32 finished;

    if (!(window->state & WINDOW_OPEN)) {
        offset = GetTilemapIndex(window->x, window->y, window->stride);
        ClearTilemapRectangle(window->tilemap + offset, window->width, window->height, 0,
                              window->stride);
        ClearTilemapRectangle(window->inner_tilemap + offset, window->width, window->height, 0,
                              window->stride);
    }
    window->drawn_width = window->target_width;
    window->drawn_height = window->target_height;
    width = window->drawn_width;
    height = window->drawn_height;
    offset = GetTilemapIndex(window->x, window->y, window->stride);
    DrawCaptionBarEdges(window->inner_tilemap + offset, width, height, window->stride);
    finished = 0;
    if (width == window->target_width && height == window->target_height)
        finished = 1;
    return finished;
}
