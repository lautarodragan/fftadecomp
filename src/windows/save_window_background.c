/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08016BD8.c
 * Original SHA-256: b2c260832863d551f70e8501f207d0c75903dc585c2e4dab900f96560bb97184
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08016BD8 SaveWindowBackground */
#include "windows/window.h"

static inline void SetArea(Rectangle *area, u8 x, u8 y, u8 width, u8 height)
{
    area->x = x;
    area->y = y;
    area->width = width;
    area->height = height;
}

enum { FULL_ROW = 30 };

/* EraseWindow puts it back. With WINDOW_SAVED_FULL_ROWS it takes the whole width of the
 * screen and one more row above and below, otherwise just the window. */
void SaveWindowBackground(Window *window, u16 *buffer)
{
    Rectangle area;

    if (window->state & WINDOW_SAVED_FULL_ROWS) {
        SetArea(&area, 0, window->y - 1, FULL_ROW, window->height + 2);
        window->saved_tilemap = buffer;
        CopyTilemapRectangle(buffer, FULL_ROW, window->tilemap, area, window->stride);
        if (window->inner_tilemap != 0) {
            window->saved_inner_tilemap = window->saved_tilemap + (window->height + 2) * FULL_ROW;
            CopyTilemapRectangle(window->saved_inner_tilemap, FULL_ROW, window->inner_tilemap, area,
                                 window->stride);
        }
    } else {
        SetArea(&area, window->x, window->y, window->width, window->height);
        window->saved_tilemap = buffer;
        CopyTilemapRectangle(buffer, window->width, window->tilemap, area, window->stride);
        if (window->inner_tilemap != 0) {
            window->saved_inner_tilemap = window->saved_tilemap + window->width * window->height;
            CopyTilemapRectangle(window->saved_inner_tilemap, window->width, window->inner_tilemap,
                                 area, window->stride);
        }
    }
}
