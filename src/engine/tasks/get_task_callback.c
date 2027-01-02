/* 0x08005C00 GetTaskCallback */
#include "engine/tasks.h"

TaskFunction GetTaskCallback(const Task *task)
{
    return task->function;
}
