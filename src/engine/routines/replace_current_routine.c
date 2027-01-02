/* 0x08006AB8 ReplaceCurrentRoutine */
#include "engine/routines.h"

void ReplaceCurrentRoutine(RoutineList *list, Routine routine)
{
    u8 current_slot;
    u8 *steps;
    u8 slot = list->current_slot;

    if (slot != NO_CURRENT_SLOT) {
        list->routines[slot] = routine;
        current_slot = list->current_slot;
        steps = list->steps;
        steps[current_slot] = 0;
    }
}
