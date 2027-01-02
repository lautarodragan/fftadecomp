/* 0x080CCC6C GetBailPrice */
#include "laws/functions.h"

extern u32 UnsignedDivide(u32 dividend, u32 divisor);

/* What it costs to get a unit out of prison before its time is over. */
u32 GetBailPrice(const Unit *unit)
{
    u32 level_factor;
    u32 time_price;
    u32 price;

    level_factor = (u8)UnsignedDivide(unit->level, 10) * 2 + 1;
    time_price = (u32)unit->sentence_battles * 1000;
    price = level_factor * time_price;
    if (price > 99999)
        price = 99999;
    return price;
}
