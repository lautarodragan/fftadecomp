/* 0x08009964 StartVBlankJobs */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#include "engine/routines.h"

typedef void (*ClearFunction)(void *destination, u32 size);

extern ClearFunction const gClearBytes[];
extern void UpdateVBlankJobs(u8 slot, u8 *step);

void StartVBlankJobs(void)
{
    gClearBytes[0](gVBlankJobs, sizeof(gVBlankJobs));
    SetRoutine(&gVBlankRoutines, VBLANK_SLOT_JOBS, UpdateVBlankJobs);
}
