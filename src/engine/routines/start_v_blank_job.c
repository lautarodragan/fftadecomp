/* 0x080098F4 StartVBlankJob */
#include "engine/routines.h"

/* Returns the place of the job.
 * ORIGINAL BUG: 0 also when there is none left. See docs/original-bugs.md. */
u32 StartVBlankJob(VBlankJobFunction function, u32 argument)
{
    u32 place = 0;
    u32 result;
    VBlankJob *job = gVBlankJobs;

check_place:
    if (job->function != 0)
        goto taken;
    job->function = function;
    job->argument = argument;
    result = place;
    goto done;

taken:
    ++job;
    ++place;
    if ((int)place < VBLANK_JOBS_MAX)
        goto check_place;
    result = 0;
done:
    return result;
}
