/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08015C90.c
 * Original SHA-256: 2f7f410a79e959b38f5fa6484ee1f3299946a44c7fb62b350c55a60d9d2c3e84
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08015C90 InitializeMenuList */
#include "windows/window.h"

extern void InitializeList(List *list, u16 *tilemap, u16 *own_tilemap, u8 x, u8 y, u8 width,
                           u8 visible_rows, u8 stride, u16 tile, u8 palette, u16 row_count);

/* The list fills the inside of the window. */
void InitializeMenuList(Menu *menu, u16 *own_tilemap, u8 window_width, u8 window_height,
                        u16 tile, u16 row_count)
{
    List *list = &menu->list;
    const Window *window = &menu->window;
    u8 x = window->x + 1;
    u8 y = window->y + 1;
    u8 width = window_width - 2;
    u8 rows = (window_height - 2) / 2;

    if (window->flags & WINDOW_NO_SIDE_MARGINS) {
        x = window->x;
        width = window_width;
    }
    if (window->flags & WINDOW_NO_ROW_MARGINS) {
        u32 even_height;

        y = window->y;
        even_height = window_height;
        if (window_height & 1)
            even_height = window_height + 1;
        rows = (u8)even_height / 2;
    }
    if ((window->flags & (WINDOW_NOTICE | WINDOW_CAPTION | WINDOW_BUBBLE)) == 0) {
        y++;
        rows = (u8)(window_height - 3) / 2;
    }
    InitializeList(list, window->tilemap, own_tilemap, x, y, width, rows, window->stride, tile,
                   window->palette, row_count);
}
