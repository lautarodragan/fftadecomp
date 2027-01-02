#include "ffta/types.h"

extern u32 IsTaskDone(void *task);

u32 func_080D9B48(void *task)
{
    return IsTaskDone(task) != 0;
}
