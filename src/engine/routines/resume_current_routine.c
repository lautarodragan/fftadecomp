/* 0x08006C48 ResumeCurrentRoutine */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#include "engine/routines.h"

void ResumeCurrentRoutine(RoutineList *list)
{
    if (list->current_slot != NO_CURRENT_SLOT)
        ((u32 *)list->routines)[list->current_slot] &= ~ROUTINE_PAUSED;
}
