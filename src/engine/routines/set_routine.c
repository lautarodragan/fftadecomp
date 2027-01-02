/* 0x08006ADC SetRoutine */
#include "engine/routines.h"

void SetRoutine(RoutineList *list, u8 slot, Routine routine)
{
    list->routines[slot] = routine;
    list->steps[slot] = 0;
}
