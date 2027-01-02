/* 0x080CCA54 CountCardTraderStock */
#include "laws/functions.h"

u8 CountCardTraderStock(void)
{
    u8 i = 0;
    u8 count = 0;

    while (i < 20) {
        if (gCardTraderStock[i] != 0)
            count++;
        i++;
    }
    return count;
}
