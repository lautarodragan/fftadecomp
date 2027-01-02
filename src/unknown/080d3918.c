#include "ffta/types.h"

typedef struct {
    u32 unknown_00;
    void *field_04;
    void *field_08;
} ManagedTaskPayload;

extern void *data_020159C0;
extern ManagedTaskPayload *GetTaskData(void *task);

/* Accessors of the payload of the task held at 0x020159C0. */
void *func_080D3918(void)
{
    return GetTaskData(data_020159C0)->field_04;
}

void *func_080D392C(void)
{
    return GetTaskData(data_020159C0)->field_08;
}
