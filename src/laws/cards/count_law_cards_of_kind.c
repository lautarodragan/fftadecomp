/* 0x08038704 CountLawCardsOfKind */
#include "laws/functions.h"

int CountLawCardsOfKind(u16 card)
{
    int count = 0;
    int i;

    for (i = 0; i < CARRIED_LAW_CARDS_MAX; ++i) {
        if (gGame.law_cards[i] == card)
            ++count;
    }
    return count;
}
