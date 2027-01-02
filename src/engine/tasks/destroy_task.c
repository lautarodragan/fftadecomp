/* 0x08005B58 DestroyTask */
#include "engine/tasks.h"

void DestroyTask(Task *task)
{
    DestroyTaskIn(gCurrentTasks, task);
}
