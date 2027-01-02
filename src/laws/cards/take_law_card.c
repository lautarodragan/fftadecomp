/* 0x08038628 TakeLawCard */
#include "laws/functions.h"

/* Adds a card. False when all places are taken. */
int TakeLawCard(u16 card)
{
    int i;

    for (i = 0; i < CARRIED_LAW_CARDS_MAX; ++i) {
        if (gGame.law_cards[i] == 0) {
            gGame.law_cards[i] = card;
            return 1;
        }
    }
    return 0;
}
