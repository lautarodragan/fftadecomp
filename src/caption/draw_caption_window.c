/* 0x08018A24 DrawCaptionWindow */
#include "text/caption.h"

u32 DrawCaptionWindow(void)
{
    u32 done = (u8)UpdateWindow(&gCaption->window);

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
