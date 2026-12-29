#include "ffta/types.h"

extern u32 func_08005BB0(void *task);

u32 func_080D9B48(void *task)
{
    return func_08005BB0(task) != 0;
}
