/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08017380.c; SHA256 2afd4e014f5207362e074e951804413748e795cfcbaea376f055ee5b30f6d6d1; upstream contributors; original notices retained; no additional license grant inferred. */
/* 0x08017380 PlaceWindowTextTiles */
#include "windows/window.h"
#include "text/text.h"

/* tile: first tile of the text. */
void PlaceWindowTextTiles(Window *window, u16 tile, u8 palette)
{
    u8 x = window->x + 1;
    u8 y = window->y + 1;
    u8 width = window->width - 2;
    u8 lines = (window->height - 2) / 2;

    if (window->flags & WINDOW_NO_SIDE_MARGINS) {
        x = window->x;
        width = window->width;
    }
    if (window->flags & WINDOW_NO_ROW_MARGINS) {
        y = window->y;
        lines = (window->height & 1) ? window->height + 1 : window->height;
        lines /= 2;
    }
    if (!(window->flags & (WINDOW_NOTICE | WINDOW_CAPTION | WINDOW_BUBBLE))) {
        y++;
        lines = (u8)(window->height - 3) / 2;
    }
    PlaceTextTiles(window->tilemap, x, y, width, lines, window->stride, tile, palette);
}
