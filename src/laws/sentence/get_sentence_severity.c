/* 0x0802DF90 GetSentenceSeverity */
#include "laws/functions.h"

/* 0 to 3, from all cards the unit ever got. */
u8 GetSentenceSeverity(const Unit *unit)
{
    const u8 *yellow_cards = &unit->yellow_cards;
    u8 total;

    total = unit->red_cards * 2 + *yellow_cards;
    if (total <= 2)
        return 0;
    if (total <= 6)
        return 1;
    if (total <= 11)
        return 2;
    {
        u32 severity = 3;
        return severity;
    }
}
