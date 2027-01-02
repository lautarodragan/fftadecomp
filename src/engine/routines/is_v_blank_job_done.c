/* 0x080099A4 IsVBlankJobDone */
#include "engine/routines.h"

u32 IsVBlankJobDone(u32 place)
{
    u32 done = 0;

    if (gVBlankJobs[place].function == 0)
        done = 1;
    return done;
}
