/* 0x08006B8C RemoveRoutine */
#include "engine/routines.h"

void RemoveRoutine(RoutineList *list, u8 slot)
{
    list->routines[slot] = (Routine)0;
}
