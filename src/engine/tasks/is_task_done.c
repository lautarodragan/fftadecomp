/* 0x08005BB0 IsTaskDone */
#include "engine/tasks.h"

u32 IsTaskDone(const Task *task)
{
    u32 done = 0;

    if (task->state == TASK_DONE)
        done = 1;
    return done;
}
