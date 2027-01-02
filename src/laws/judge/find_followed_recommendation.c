/* 0x0813522C FindFollowedRecommendation */
#include "laws/functions.h"
typedef short s16;

/* As FindBrokenLaw, for the recommended actions of the laws in force. */
u8 FindFollowedRecommendation(const void *actor, const void *target, u16 ability,
                              u8 reaction, u16 amount, const void *statuses)
{
    int i;

    for (i = 0; i < gGame.battle.law_count; i++) {
        if (ActionMatchesLaw(actor, target, ability, reaction, 0, (s16)amount, statuses,
                             &gLaws[gLaws[gGame.battle.laws[i]].recommended]))
            return (u8)(i + 1);
    }
    return 0;
}
