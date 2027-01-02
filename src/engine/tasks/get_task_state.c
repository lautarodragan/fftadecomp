/* 0x08005BAC GetTaskState */
#include "engine/tasks.h"

u16 GetTaskState(const Task *task)
{
    return task->state;
}
