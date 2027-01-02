#include "ffta/types.h"

extern u32 IsTaskDone(void *task);

u32 func_081164C8(void *task)
{
    if (IsTaskDone(task))
        return 1;
    return 0;
}
