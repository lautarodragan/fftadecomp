/* 0x08000438 RunVBlankRoutines */
#include "engine/routines.h"

/* This object is compiled without optimization. A name instead of the address would
 * leave an unused pointer in the data. */
#define VBLANK_ROUTINES ((RoutineList *)0x03000880)      /* gVBlankRoutines */
#define VBLANK_ROUTINE_2 ((RoutineList *)0x030027E0)     /* gVBlankRoutine2 */

void RunVBlankRoutines(void)
{
    RunRoutines(VBLANK_ROUTINES, 4);
    RunRoutines(VBLANK_ROUTINE_2, 1);
}
