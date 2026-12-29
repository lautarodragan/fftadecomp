#include "ffta/types.h"

extern u8 func_080DB944(u32 mode, void *actor);
extern void *func_080DD47C(void *record);

u8 func_080DC1A4(void)
{
    return func_080DB944(0, 0);
}

u8 func_080DC1B8(void *record)
{
    return func_080DB944(4, func_080DD47C(record));
}
