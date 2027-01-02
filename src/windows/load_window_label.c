/* 0x08016E4C LoadWindowLabel */
#include "windows/window.h"

extern u32 LoadWindowLabelTiles(u8 *buffer, u16 tile, u8 label);

enum { LABEL_NUMBER = 0x7F, FIRST_LABEL_TILE = 62, SECOND_LABEL_TILE = 68, NOTICE_LABEL_TILE = 74 };

void LoadWindowLabel(Window *window, u8 *buffer, u8 first)
{
    u32 label;
    u16 tile;

    if (first != 0) {
        label = window->first_label & LABEL_NUMBER;
        tile = FIRST_LABEL_TILE;
    } else {
        label = window->second_label & LABEL_NUMBER;
        tile = SECOND_LABEL_TILE;
    }
    if (window->flags & WINDOW_NOTICE)
        tile = NOTICE_LABEL_TILE;
    LoadWindowLabelTiles(buffer, tile, label);
}
