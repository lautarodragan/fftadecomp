/* 0x08006954 RestartBlendKeyframes */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define RestartBlendKeyframes RestartBlendKeyframes
#include "ffta/types.h"

typedef struct TaskPayload {
    u8 unknown_00[0x0A];
    u16 field_0a;
} TaskPayload;

void *GetTaskData(void *task);
void SetTaskState(void *task, u16 value);

void RestartBlendKeyframes(void *task)
{
    TaskPayload *payload = GetTaskData(task);

    payload->field_0a = 0;
    SetTaskState(task, 0x100);
}
