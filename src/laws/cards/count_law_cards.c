/* 0x080CCA80 CountLawCards */
#include "laws/functions.h"

u8 CountLawCards(void)
{
    u8 i = 0;
    u8 count = 0;

    while (i < CARRIED_LAW_CARDS_MAX) {
        if (gGame.law_cards[i] != 0)
            count++;
        i++;
    }
    return count;
}
