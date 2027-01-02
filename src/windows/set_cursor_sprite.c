/* 0x08017FA8 SetCursorSprite */
#include "windows/window.h"

void SetCursorSprite(CursorSprite *cursor, const void *image, s16 x, s16 y)
{
    cursor->image = image;
    cursor->x = x;
    cursor->y = y;
}
