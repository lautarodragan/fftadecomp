/* 0x08006AF8 SetRoutineAtStep */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#include "engine/routines.h"

void SetRoutineAtStep(RoutineList *list, u8 slot, Routine routine, u8 step)
{
    list->routines[slot] = routine;
    list->steps[slot] = step;
}
