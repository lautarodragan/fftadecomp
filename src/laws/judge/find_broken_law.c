/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08135750.c
 * Original SHA-256: 0f54dbe0060fb9cd051bd0203f881e2f357e6c7b06295f2a448308edbdb5e0cb
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08135750 FindBrokenLaw */
#include "laws/functions.h"
typedef short s16;

/* The first law in force that an action breaks: its slot + 1, or 0. */
u8 FindBrokenLaw(const void *actor, const void *target, u16 ability, u8 reaction,
                 u16 amount, const void *statuses)
{
    int i;

    for (i = 0; i < gGame.battle.law_count; i++) {
        if (ActionMatchesLaw(actor, target, ability, reaction, 0, amount, statuses,
                             &gLaws[gGame.battle.laws[i]]))
            return i + 1;
    }
    return 0;
}
