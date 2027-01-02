#include "ffta/types.h"

extern u32 IsTaskDone(void *task);

/* 1 while IsTaskDone reports the task, else 0. */
u32 func_080D3EE8(void *task)
{
    if (IsTaskDone(task))
        return 1;
    return 0;
}
