#include "ffta/unsigned_types.h"
struct TaskNode;
struct TaskPayload { u16 unaccessed0; u16 flags; };
extern struct TaskNode *data_020159C0;
extern struct TaskPayload *GetCurrentTaskPayload(struct TaskNode *);

void SetCurrentTaskPayloadFlag2(u8 disable)
{
    struct TaskPayload *payload = GetCurrentTaskPayload(data_020159C0);
    if (disable != 0)
        payload->flags &= ~4;
    else
        payload->flags |= 4;
}
