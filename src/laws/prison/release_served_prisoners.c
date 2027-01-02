/* 0x080CCCA0 ReleaseServedPrisoners */
#include "laws/functions.h"

void ReleaseServedPrisoners(void)
{
    u8 i;

    for (i = 0; i < 24; i++) {
        if (gGame.units[i].character != 0 && gGame.units[i].sentence_battles == 0 &&
            (gGame.units[i].flags & UNIT_FLAG_IN_PRISON) != 0)
            ReleaseFromPrison(&gGame.units[i]);
    }
}
