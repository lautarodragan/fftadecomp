/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080098C4.c; SHA256 3429b657429d4b804d9c1546c6481494b76550ca3ff4df67653d68030e1e16a9; upstream contributors; original notices retained; no additional license grant inferred. */

#include "ffta/types.h"
#include "engine/routines.h"

void UpdateVBlankJobs(u8 slot, u8 *step)
{
    s32 index;

    for (index = 0; index < VBLANK_JOBS_MAX; index++) {
        VBlankJob *job = &gVBlankJobs[index];

        if (job->function != 0 && job->function(job->argument) != 0)
            job->function = 0;
    }
}
