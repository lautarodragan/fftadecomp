#include "ffta/types.h"

extern u32 func_08005BB0(void *task);

/* 1 while func_08005BB0 reports the task, else 0. */
u32 func_080D3EE8(void *task)
{
    if (func_08005BB0(task))
        return 1;
    return 0;
}
