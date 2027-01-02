/* 0x08005BFC GetTaskData */
#include "engine/tasks.h"

void *GetTaskData(Task *task)
{
    return task->data;
}
