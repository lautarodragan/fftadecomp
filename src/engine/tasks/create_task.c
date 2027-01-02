/* 0x08005B6C CreateTask */
#include "engine/tasks.h"

/* The turn of the other half: the task is called for the first time in the next frame. */
Task *CreateTask(TaskFunction function, u16 data_bytes, const TaskEvent *event, Task *parent)
{
    Task *task;

    task = CreateTaskIn(gCurrentTasks, function, data_bytes, event, parent);
    task->turn = gCurrentTasks->turn ^ 1U;
    return task;
}
