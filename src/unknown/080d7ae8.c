#include "ffta/types.h"

typedef struct {
    u8 unknown_00[8];
    u32 field_08;
    u32 field_0C;
} Payload080D7AE8;

extern Payload080D7AE8 *GetTaskData(void *task);

void func_080D7AE8(void *task, u32 value)
{
    GetTaskData(task)->field_08 = value;
}

void func_080D7AF8(void *task, u32 value)
{
    GetTaskData(task)->field_0C = value;
}
