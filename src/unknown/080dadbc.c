#include "ffta/types.h"

extern u16 GetTaskState(void *task);
extern u32 IsTaskDone(void *task);

/* 1 once the task state is past 0x101 or IsTaskDone reports it. */
u32 func_080DADBC(void *task)
{
    if (GetTaskState(task) <= 0x101 && !IsTaskDone(task))
        return 0;
    return 1;
}
