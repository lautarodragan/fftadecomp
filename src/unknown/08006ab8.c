#include "engine/tasks/task_group.h"

void RecoveredSetCurrentTaskCallback(struct TaskGroup *group,
                                     TaskCallback callback)
{
    TaskU8 current_slot;
    TaskU8 *state;
    TaskU8 slot = group->current_slot;

    if (slot != 0xff) {
        group->callbacks[slot] = callback;
        current_slot = group->current_slot;
        state = group->slot_state;
        state[current_slot] = 0;
    }
}
