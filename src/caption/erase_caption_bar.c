/* 0x08018A0C EraseCaptionBar */
#include "text/caption.h"

extern u32 UpdateCaptionBar(Window *window);

u32 EraseCaptionBar(void)
{
    return (u8)UpdateCaptionBar(&gCaption->window);
}
