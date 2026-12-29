#include "ffta/types.h"

extern u16 func_08005BAC(void *task);
extern u32 func_08005BB0(void *task);

/* 1 once the task state is past 0x101 or func_08005BB0 reports it. */
u32 func_080DADBC(void *task)
{
    if (func_08005BAC(task) <= 0x101 && !func_08005BB0(task))
        return 0;
    return 1;
}
