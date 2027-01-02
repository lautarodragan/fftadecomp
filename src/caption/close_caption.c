/* 0x08018AA8 CloseCaption */
#include "text/caption.h"

void CloseCaption(void)
{
    gCaption->flags |= CAPTION_CLOSE;
}
