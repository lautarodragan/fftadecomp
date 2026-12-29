#include "ffta/types.h"

extern u32 func_08005BB0(void *task);

u32 func_080F11F0(void *task)
{
    if (func_08005BB0(task))
        return 1;
    return 0;
}
