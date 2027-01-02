/* 0x08017180 UpdateWindow */
#include "windows/window.h"

extern void StepWindowSize(Window *window);
extern void DrawWindow(u16 *tilemap, u16 *inner_tilemap, u8 width, u8 height, u16 flags, u8 stride,
                       u16 border_tile, u16 inner_tile, u8 palette);
extern void DrawWindowLabels(Window *window, u16 offset, u8 width);

/* One step of opening or closing. Returns 1 at the last one. */
u32 UpdateWindow(Window *window)
{
    u8 y;
    u16 width;
    u16 height;
    u16 offset;
    u32 finished;

    if (!(window->state & WINDOW_OPEN))
        EraseWindow(window);
    StepWindowSize(window);
    y = window->y;
    width = window->drawn_width;
    height = window->drawn_height;
    {
        u8 x = window->x;

        offset = y;
        offset = GetTilemapIndex(x, offset, window->stride);
    }
    if (window->motion & WINDOW_GROW_BOTH_WAYS)
        offset += (window->width - width) >> 1;
    else if (window->motion & WINDOW_GROW_LEFT)
        offset += window->width - width;

    if ((window->state & WINDOW_OPEN) && width > 2 && height > 2) {
        if (window->state & WINDOW_SAVED_FULL_ROWS) {
            u16 row = GetTilemapIndex(0, y - 1, window->stride);

            ClearTilemapRectangle(window->tilemap + row, 30, window->target_height + 2, 0,
                                  window->stride);
            ClearTilemapRectangle(window->inner_tilemap + row, 30, window->target_height + 2, 0,
                                  window->stride);
        } else {
            ClearTilemapRectangle(window->tilemap + offset, width, height, 0, window->stride);
        }
    }
    if (window->inner_tilemap)
        DrawWindow(window->tilemap + offset, window->inner_tilemap + offset, width, height,
                   window->flags, window->stride, window->border_tile, window->inner_tile,
                   window->palette);
    else
        DrawWindow(window->tilemap + offset, 0, width, height, window->flags, window->stride,
                   window->border_tile, window->inner_tile, window->palette);
    DrawWindowLabels(window, offset, width);
    finished = 0;
    if (width == window->target_width && height == window->target_height)
        finished = 1;
    return finished;
}
