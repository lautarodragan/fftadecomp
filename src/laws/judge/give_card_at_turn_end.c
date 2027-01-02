/* 0x08134B38 GiveCardAtTurnEnd */
#include "laws/functions.h"
typedef int s32;

/* Called when BreaksTurnEndLaw is true. The law slot is 0, so GiveCard returns at
 * once and no card is given. No retail day has such a law. */
u8 GiveCardAtTurnEnd(Unit *unit)
{
    return (u8)GiveCard(unit, 0, 0, 0, 0, 0, 1, 1, 0);
}
