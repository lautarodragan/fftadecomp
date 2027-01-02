/* 0x08017FE8 DrawCursorSprite */
#include "windows/window.h"

extern void DrawFrontSprite(const void *image, s32 x, s32 y, s32 object_mode, s32 mosaic,
                      s32 color_mode, s32 flip_x, s32 flip_y, s32 tile, s32 priority,
                      s32 palette);

void DrawCursorSprite(const CursorSprite *cursor)
{
    const void *image = cursor->image;
    int x = cursor->x + cursor->offset_x;
    int y = cursor->y + cursor->offset_y;

    DrawFrontSprite(image, x, y, 0, 0, 0, 0, 0, cursor->tile, 0, cursor->palette);
}
