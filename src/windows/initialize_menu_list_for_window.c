/* 0x08016210 InitializeMenuListForWindow */
#include "windows/window.h"

extern void InitializeMenuList(Menu *menu, u16 *own_tilemap, u8 window_width, u8 window_height,
                               u16 tile, u16 row_count);

void InitializeMenuListForWindow(Menu *menu, u16 *own_tilemap, u16 tile, u16 row_count)
{
    InitializeMenuList(menu, own_tilemap, menu->window.width, menu->window.height, tile,
                       row_count);
}
