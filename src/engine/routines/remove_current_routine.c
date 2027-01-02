/* 0x08006B9C RemoveCurrentRoutine */
#include "engine/routines.h"

void RemoveCurrentRoutine(RoutineList *list)
{
    if (list->current_slot != NO_CURRENT_SLOT)
        list->routines[list->current_slot] = 0;
}
