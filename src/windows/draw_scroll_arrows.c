/* 0x08017F04 DrawScrollArrows */
#include "windows/window.h"
#include "text/text_context.h"

extern void DrawFrontSprite(const void *image, s32 x, s32 y, s32 object_mode, s32 mosaic,
                      s32 color_mode, s32 flip_x, s32 flip_y, s32 tile, s32 priority,
                      s32 palette);
extern void DrawFrontSpritePlain(const void *image, s32 x, s32 y, s32 tile, s32 priority,
                            s32 palette);
extern const u8 gScrollArrowImage[];
extern u8 GetListHeight(const List *list);

void DrawScrollArrows(ListCursor *arrows)
{
    if ((arrows->flags & LIST_ARROWS_STILL) == 0) {
        arrows->timer = (arrows->timer + 1) & 7;
        if (arrows->timer == 0)
            arrows->row ^= 1;
    }
    if (arrows->flags & LIST_CURSOR_MARK)
        DrawFrontSpritePlain(gScrollArrowImage, arrows->x, arrows->y - arrows->row,
                        gTextContext.cursor_tile, 0, 0);
    if (arrows->flags & LIST_CURSOR_RIGHT) {
        u16 top = GetListHeight(arrows->data) * 8 + 8 + arrows->y;
        u32 y = top;
        u32 moved = arrows->row;

        y += moved;
        DrawFrontSprite(gScrollArrowImage, arrows->x, y, 0, 0, 0, 0, 1,
                  gTextContext.cursor_tile, 0, 0);
    }
}
