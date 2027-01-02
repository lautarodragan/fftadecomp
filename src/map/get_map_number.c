/* 0x0801AE00 GetMapNumber */
#include "map/map.h"

u16 GetMapNumber(void)
{
    return gMapGrid.map + 1;
}
