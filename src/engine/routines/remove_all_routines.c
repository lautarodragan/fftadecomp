/* 0x08006BB4 RemoveAllRoutines */
#include "engine/routines.h"

void RemoveAllRoutines(RoutineList *list)
{
    int slot;

    list->working = 0;
    list->current_slot = NO_CURRENT_SLOT;
    slot = list->slot_count - 1;
    for (; slot >= 0; --slot)
        list->routines[slot] = (Routine)0;
}
