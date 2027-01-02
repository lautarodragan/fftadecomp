/* 0x0803865C ReplaceLawCardAt */
#include "laws/functions.h"

/* Puts a card at a place and returns the one that was there. The caller checks
 * the place. */
u32 ReplaceLawCardAt(u32 card, u16 place)
{
    u16 old = gGame.law_cards[place];

    gGame.law_cards[place] = card;
    return old;
}
