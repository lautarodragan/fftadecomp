/* 0x08005B18 DestroyFirstTask */
#include "engine/tasks.h"

void DestroyFirstTask(TaskList *tasks)
{
    if (tasks->first != 0)
        DestroyTaskIn(tasks, tasks->first);
}
