/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08016FE4.c
 * Original SHA-256: e1921dcea3a568bff58ed10455173fdcb233573de04e3370d0355da49bf32d71
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08016FE4 EraseWindow */
#include "windows/window.h"

static inline void SetArea(Rectangle *area, u8 x, u8 y, u8 width, u8 height)
{
    area->x = x;
    area->y = y;
    area->width = width;
    area->height = height;
}

enum { FULL_ROW = 30 };

void EraseWindow(Window *window)
{
    Rectangle area;
    u16 offset;

    if (window->state & WINDOW_SAVED_FULL_ROWS)
        SetArea(&area, 0, 0, FULL_ROW, window->height + 2);
    else
        SetArea(&area, 0, 0, window->width, window->height);

    offset = GetTilemapIndex(window->x, window->y, window->stride);
    if (window->saved_tilemap) {
        if (window->state & WINDOW_SAVED_FULL_ROWS) {
            u16 *destination = window->tilemap + GetTilemapIndex(0, window->y - 1, window->stride);

            CopyTilemapRectangle(destination, window->stride, window->saved_tilemap, area, FULL_ROW);
        } else {
            CopyTilemapRectangle(window->tilemap + offset, window->stride, window->saved_tilemap,
                                 area, window->width);
        }
    } else if (window->motion & WINDOW_AT_ONCE) {
        ClearTilemapRectangle(window->tilemap + offset, window->width, window->height, 0,
                              window->stride);
    } else {
        if (window->motion & WINDOW_GROW_BOTH_WAYS)
            offset += (window->width - window->drawn_width) >> 1;
        else if (window->motion & WINDOW_GROW_LEFT)
            offset += window->width - window->drawn_width;
        ClearTilemapRectangle(window->tilemap + offset, window->drawn_width, window->drawn_height,
                              0, window->stride);
    }

    if (window->saved_inner_tilemap) {
        if (window->state & WINDOW_SAVED_FULL_ROWS) {
            u16 *destination = window->inner_tilemap
                + GetTilemapIndex(0, window->y - 1, window->stride);

            CopyTilemapRectangle(destination, window->stride, window->saved_inner_tilemap, area,
                                 FULL_ROW);
        } else {
            CopyTilemapRectangle(window->inner_tilemap + offset, window->stride,
                                 window->saved_inner_tilemap, area, window->width);
        }
    } else if (window->motion & WINDOW_AT_ONCE) {
        ClearTilemapRectangle(window->inner_tilemap + offset, window->width, window->height, 0,
                              window->stride);
    } else {
        ClearTilemapRectangle(window->inner_tilemap + offset, window->drawn_width,
                              window->drawn_height, 0, window->stride);
    }
}
