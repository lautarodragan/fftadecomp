/* 0x08006B5C DisposeRoutines */
#include "engine/routines.h"

void DisposeRoutines(RoutineList *list)
{
    int slot;

    list->working = 0;
    list->current_slot = NO_CURRENT_SLOT;
    slot = list->slot_count - 1;
    for (; slot >= 0; --slot)
        list->routines[slot] = (Routine)0;
    list->slot_count = 0;
}
