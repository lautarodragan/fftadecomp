/* 0x08018A24 DrawCaptionWindow */
#define ADDRESS_02009190 0x02009190

#include "ffta/unsigned_types.h"
typedef signed char s8;
typedef int s32;
extern u8 *gCaption;
extern u32 UpdateWindow(void*);
extern void PlaceTextTiles(void*,u32,u32,u32,u32,u32,u32,u32);

u32 DrawCaptionWindow(void);
u32 DrawCaptionWindow(void)
{
    u32 update_status=(u8)UpdateWindow(gCaption+20);
    if(update_status) {
        u8 *context=gCaption;
        void *pixels;
        u32 x;
        s32 signed_y;
        u32 y_argument;
        u32 root_address;
        /* Preserve this actual captured root separately from the later reload. */
        pixels=*(void **)(*(u8 **)context+20);
        x=(u8)(context[10]+1);
        signed_y=*(s8 *)(context+11);
        /* The signed working source is preserved; each branch defines the
         * independently normalized LOW8 call argument. */
        if(context[14]&2)
            y_argument=(u8)(signed_y+1);
        else
            y_argument=(u8)signed_y;
        /* Native rematerializes the actual pointer-cell address after the
         * coordinate branch, rather than retaining the old address over it. */
        root_address=ADDRESS_02009190;
        context=*(u8 **)root_address;
        PlaceTextTiles(pixels,x,y_argument,context[9],context[16],32,
            *(u16 *)(context+12),11);
    }
    return update_status;
}
