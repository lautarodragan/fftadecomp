/* 0x08005BA8 SetTaskState */
#include "engine/tasks.h"

void SetTaskState(Task *task, u16 state)
{
    task->state = state;
}
