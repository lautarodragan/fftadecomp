/* 0x08038694 RemoveLawCard */
#include "laws/functions.h"

int RemoveLawCard(u16 card)
{
    int i;

    for (i = 0; i < CARRIED_LAW_CARDS_MAX; ++i) {
        if (gGame.law_cards[i] == card) {
            gGame.law_cards[i] = 0;
            return 1;
        }
    }
    return 0;
}
