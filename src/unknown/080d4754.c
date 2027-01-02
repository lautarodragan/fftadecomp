#include "ffta/types.h"

extern u32 IsTaskDone(void *task);

u32 func_080D4754(void *task)
{
    if (IsTaskDone(task))
        return 1;
    return 0;
}
