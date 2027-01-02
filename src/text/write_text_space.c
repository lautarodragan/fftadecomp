/* 0x08018CB8 WriteTextSpace */
#include "text/text.h"

/* Moves the pen by this many pixels, left if negative. */
u16 WriteTextSpace(u8 *destination, s8 pixels)
{
    int distance;

    if (pixels == 0)
        return 0;
    destination[0] = TEXT_CODE;
    destination[1] = pixels < 0 ? TEXT_MOVE_LEFT : TEXT_MOVE_RIGHT;
    distance = (s8)(u8)pixels;
    if (distance < 0)
        distance = -distance;
    destination[2] = (u8)distance;
    return 3;
}
