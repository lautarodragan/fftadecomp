/* 0x08006C6C SetCurrentRoutineStep */
#include "engine/routines.h"

void SetCurrentRoutineStep(RoutineList *list, u8 step)
{
    if (list->current_slot != NO_CURRENT_SLOT)
        list->steps[list->current_slot] = step;
}
