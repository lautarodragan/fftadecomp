/* 0x08017DB4 InitializeScrollArrows */
#include "windows/window.h"

extern void (*const gClearBytes)(void *destination, u32 size);
extern u8 GetListWidth(const List *list);
extern void UpdateScrollArrowFlags(ListCursor *arrows);

/* draw: DrawScrollArrows. flags 0x20: 8 pixels further left. */
void InitializeScrollArrows(ListCursor *arrows, List *list, void (*draw)(ListCursor *arrows),
                            u32 flags_arg)
{
    u8 flags = flags_arg;

    if (draw == 0) {
        gClearBytes(arrows, sizeof(*arrows));
    } else {
        arrows->draw = draw;
        arrows->data = list;
        arrows->flags = flags == 0 ? 0x11 : flags;
        arrows->phase = 0;
        arrows->row_y = 0;
        arrows->x = (GetListWidth(list) + list->x) << 3;
        if (arrows->flags & 0x20)
            arrows->x -= 8;
        arrows->y = (list->y << 3) - 4;
        arrows->row = 0;
        arrows->timer = 0;
        arrows->row_y = 0;
        UpdateScrollArrowFlags(arrows);
    }
}
