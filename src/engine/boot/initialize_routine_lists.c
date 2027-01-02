/* 0x0800052C InitializeRoutineLists */
#include "engine/routines.h"

/* This object is compiled without optimization. A name instead of the address would
 * leave an unused pointer in the data. */
#define VBLANK_ROUTINES ((RoutineList *)0x03000880)      /* gVBlankRoutines */
#define VBLANK_ROUTINE_2 ((RoutineList *)0x030027E0)     /* gVBlankRoutine2 */
#define MAIN_ROUTINES ((RoutineList *)0x03000E10)        /* gMainRoutines */
/* Storage of the slots and the steps. */
#define VBLANK_SLOTS ((Routine *)0x03002860)
#define VBLANK_STEPS ((u8 *)0x03000EB8)
#define VBLANK_2_SLOT ((Routine *)0x03000E4C)
#define VBLANK_2_STEP ((u8 *)0x030009A8)
#define MAIN_SLOTS ((Routine *)0x03002800)
#define MAIN_STEPS ((u8 *)0x030027D0)

#define UPDATE_GAME_MODE ((Routine)0x08003661)           /* UpdateGameMode */

void InitializeRoutineLists(void)
{
    InitializeRoutines(VBLANK_ROUTINES, VBLANK_SLOTS, VBLANK_STEPS, 4);
    InitializeRoutines(VBLANK_ROUTINE_2, VBLANK_2_SLOT, VBLANK_2_STEP, 1);
    InitializeRoutines(MAIN_ROUTINES, MAIN_SLOTS, MAIN_STEPS, 3);
    SetRoutine(MAIN_ROUTINES, MAIN_SLOT_GAME_MODE, UPDATE_GAME_MODE);
}
