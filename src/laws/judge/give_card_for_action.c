/* 0x08134AFC GiveCardForAction */
#include "laws/functions.h"
typedef short s16;
typedef int s32;

u8 GiveCardForAction(Unit *unit, u32 target, u16 ability, u8 reaction, s16 amount,
                     u32 statuses, u8 card, u8 law_slot)
{
    return (u8)GiveCard(unit, target, ability, reaction,
        amount, statuses, card, 0, law_slot);
}
