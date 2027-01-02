/* 0x08006BE0 PauseRoutine */
#include "engine/routines.h"

/* Works only while a routine of the list is running, like the three siblings. */
void PauseRoutine(RoutineList *list, u8 slot)
{
    u32 routine;

    if (list->current_slot != NO_CURRENT_SLOT) {
        routine = (u32)list->routines[slot];
        list->routines[slot] = (Routine)(routine | ROUTINE_PAUSED);
    }
}
