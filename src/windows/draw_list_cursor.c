/* 0x08017E80 DrawListCursor */
#include "windows/window.h"
#include "text/text_context.h"

extern void DrawFrontSprite(const void *image, s32 x, s32 y, s32 object_mode, s32 mosaic,
                      s32 color_mode, s32 flip_x, s32 flip_y, s32 tile, s32 priority,
                      s32 palette);
extern void DrawFrontSpritePlain(const void *image, s32 x, s32 y, s32 tile, s32 priority,
                            s32 palette);
extern const u8 gListMarkImage[];
extern const u8 gListHandImage[];

static inline void Draw(ListCursor *cursor)
{
    if (cursor->flags & LIST_CURSOR_MARK) {
        DrawFrontSpritePlain(gListMarkImage, cursor->x + 15, 1 + (cursor->y + cursor->row_y),
                        cursor->phase + gTextContext.cursor_tile, 0, 0);
    } else {
        int offset = (cursor->flags & LIST_CURSOR_RIGHT) ? 24 : 0;

        DrawFrontSprite(gListHandImage, cursor->x + offset, cursor->y + cursor->row_y, 0, 0, 0,
                  (cursor->flags >> 3) & 1, 0, 0, 0, 0);
    }
}

void DrawListCursor(ListCursor *cursor)
{
    ListCursor *same = cursor;

    Draw(same);
}
