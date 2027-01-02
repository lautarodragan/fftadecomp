#include "ffta/types.h"

extern u32 IsTaskDone(void *task);

u32 func_080E05BC(void *task)
{
    if (IsTaskDone(task))
        return 1;
    return 0;
}
