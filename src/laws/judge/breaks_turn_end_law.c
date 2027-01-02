/* 0x08135624 BreaksTurnEndLaw */
#include "laws/functions.h"
typedef short s16;

/* Laws about the HP left at the end of the turn. */
int BreaksTurnEndLaw(const void *unit)
{
    u8 broken = 0;
    int i;

    for (i = 0; i < gGame.battle.law_count; i++) {
        broken |= ActionMatchesLaw(unit, 0, 0, 0, 1, 0, 0,
                                   &gLaws[gGame.battle.laws[i]]);
    }
    return broken;
}
