/* 0x080CCAAC AddLawCard */
#include "laws/functions.h"

/* As TakeLawCard, but does not say whether there was room. */
void AddLawCard(u16 card)
{
    u8 i = 0;

    do {
        u16 *place = &gLawCards[i];

        if (*place == 0) {
            *place = card;
            break;
        }
        i++;
    } while (i < CARRIED_LAW_CARDS_MAX);
}
