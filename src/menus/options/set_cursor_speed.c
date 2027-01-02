/* 0x08009920 SetCursorSpeed */
#include "engine/keys.h"

void SetCursorSpeed(u8 speed)
{
    switch (speed) {
    case 2:
        gKeys.first_delay = 25;
        gKeys.next_delay = 8;
        break;
    case 1:
        gKeys.first_delay = 15;
        gKeys.next_delay = 4;
        break;
    case 0:
    default:
        gKeys.first_delay = 10;
        gKeys.next_delay = 2;
        break;
    }
}
