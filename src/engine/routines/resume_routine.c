/* 0x08006C24 ResumeRoutine */
#include "engine/routines.h"

void ResumeRoutine(RoutineList *list, u8 slot)
{
    if (list->current_slot != NO_CURRENT_SLOT) {
        Routine *routines = list->routines;
        u32 routine = (u32)routines[slot];

        routines[slot] = (Routine)(routine & ~ROUTINE_PAUSED);
    }
}
