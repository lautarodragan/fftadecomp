/* 0x080386C8 RemoveLawCards */
#include "laws/functions.h"

/* Removes up to `limit` cards of one kind and returns how many it found. */
int RemoveLawCards(u16 card, int limit)
{
    int removed = 0;
    int i;

    for (i = 0; i < CARRIED_LAW_CARDS_MAX; ++i) {
        if (gGame.law_cards[i] == card) {
            gGame.law_cards[i] = 0;
            ++removed;
            if (removed >= limit)
                break;
        }
    }
    return removed;
}
