/* 0x0802D764 CountActiveLaws */
#include "laws/functions.h"

u8 CountActiveLaws(void)
{
    int count = 0;
    int i;

    for (i = 0; i < gGame.battle.law_slots; i++) {
        if (gGame.battle.laws[i] != LAW_NONE)
            count++;
    }
    return count;
}
