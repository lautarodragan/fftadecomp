/* 0x08006B14 AddRoutine */
#include "engine/routines.h"

/* Returns the slot, or slot_count when all are taken. */
u8 AddRoutine(RoutineList *list, Routine routine)
{
    u8 slot = 0;

    while (slot < list->slot_count) {
        if (list->routines[slot] == (Routine)0) {
            list->routines[slot] = routine;
            list->steps[slot] = 0;
            break;
        }
        ++slot;
    }
    return slot;
}
