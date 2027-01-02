/* 0x08005C04 SendTaskEvent */
#include "engine/tasks.h"

u32 SendTaskEvent(Task *task, TaskEvent *event)
{
    return task->function(task, event, task->data);
}
