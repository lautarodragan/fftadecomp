/* 0x080069F4 RunRoutines */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations.
 * Local adaptation: hex dump removed from a comment. */

#include "ffta/types.h"
#include "engine/routines.h"

/* Calls every routine of the list once, or only one of them: see RoutineRunMode. */
void RunRoutines(RoutineList *list, u8 count)
{
    u8 run_count = 0;
    int slot;

    switch (list->run_mode) {
    case RUN_ALL_ROUTINES:
        for (slot = 0; slot < count; slot++) {
            s32 routine = (s32)list->routines[slot];

            if (routine != 0) {
                if (routine >= 0) {             /* bit 31: paused */
                    list->current_slot = slot;
                    ((Routine)routine)(slot, &list->steps[slot]);
                    run_count++;
                }
            }
        }
        list->current_slot = NO_CURRENT_SLOT;
        break;

    case RUN_NO_ROUTINES:
        break;

    case 0xFF:
        list->slot_count = run_count;
        break;

    default:
        slot = list->run_mode - 1;
        if (list->routines[slot] != 0) {
            list->current_slot = slot;
            list->routines[slot](slot, &list->steps[slot]);
            run_count++;
        }
        break;
    }

    list->run_count = run_count;
}
