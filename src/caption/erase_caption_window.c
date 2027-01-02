/* 0x08018A90 EraseCaptionWindow */
#include "text/caption.h"

u32 EraseCaptionWindow(void)
{
    return (u8)UpdateWindow(&gCaption->window);
}
