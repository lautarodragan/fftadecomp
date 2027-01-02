#include "ffta/types.h"

typedef struct {
    u8 unknown_00[6];
    u8 value;
} Payload080D480C;

extern Payload080D480C *GetTaskData(void *task);

void func_080D480C(void *task, u16 value)
{
    GetTaskData(task)->value = value;
}
