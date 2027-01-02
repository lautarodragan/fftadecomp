/* 0x080189A0 DrawCaptionBar */
#include "text/caption.h"

extern u8 UpdateCaptionBar(Window *window);

u32 DrawCaptionBar(void)
{
    u32 done = (u8)UpdateCaptionBar(&gCaption->window);

    if (done) {
        u16 *tilemap = gCaption->layer->tilemap;
        u8 x = gCaption->x + 1;
        s32 top = gCaption->y;
        u8 y;

        if (gCaption->flags & CAPTION_WINDOW)
            y = top + 1;
        else
            y = top;
        PlaceTextTiles(tilemap, x, y, gCaption->width, gCaption->lines, 32, gCaption->tile, 11);
    }
    return done;
}
