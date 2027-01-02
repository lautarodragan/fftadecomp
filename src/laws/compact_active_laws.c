/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0802D7A0.c; SHA256 a27cb6e8c499b89622bffea26ffe3218fdd3c7f3acceea150c683cc66a90170c; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */
/* 0x0802D7A0 CompactActiveLaws */
#include "laws/functions.h"

extern void (*gCopyBytes[])(void *destination, const void *source, u32 size) __asm__("data_0836D4BC");

/* Moves the laws behind a free slot one place forward, until the first
 * CountActiveLaws() slots are filled. */
void CompactActiveLaws(void)
{
    Battle *battle = &gBattle;
    int count = CountActiveLaws();
    int holes;
    int i;

    if (count == 0)
        return;

    holes = 0;
    i = 0;
    while (i < count) {
        if (battle->laws[i] == LAW_NONE) {
            int next_holes = holes + 1;

            gCopyBytes[0](&battle->laws[i], &battle->laws[i + 1],
                          (ACTIVE_LAWS_MAX - (i + next_holes)) * sizeof(battle->laws[0]));
            battle->laws[ACTIVE_LAWS_MAX - next_holes] = LAW_NONE;
            holes = next_holes;
        } else {
            i++;
        }
    }
}
