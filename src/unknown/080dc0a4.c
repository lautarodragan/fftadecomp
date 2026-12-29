#include "ffta/types.h"

extern void *func_080DD4B4(void *record, u8 index);
extern u8 func_080DB8AC(void *record);

u8 func_080DC0A4(void *record, u8 index)
{
    return func_080DB8AC(func_080DD4B4(record, index));
}
