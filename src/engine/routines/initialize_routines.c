/* 0x08006A7C InitializeRoutines */
#include "engine/routines.h"

void InitializeRoutines(RoutineList *list, Routine *routines, u8 *steps, u32 count)
{
    int slot;

    list->working = 0;
    list->run_count = 0;
    list->run_mode = RUN_ALL_ROUTINES;
    list->slot_count = (u8)count;
    list->current_slot = NO_CURRENT_SLOT;
    list->routines = routines;
    list->steps = steps;

    slot = list->slot_count - 1;
    for (; slot >= 0; --slot) {
        list->routines[slot] = (Routine)0;
        list->steps[slot] = 0;
    }
}
