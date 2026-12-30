#define ADDRESS_020159C0 0x020159c0

#include "ffta/unsigned_types.h"
struct TaskNode;
struct TaskPayload { u16 unaccessed0; u16 flags; };
extern struct TaskPayload *GetCurrentTaskPayload(struct TaskNode *);

void SetCurrentTaskPayloadFlag3(u8 disable)
{
    struct TaskPayload *payload = GetCurrentTaskPayload(*(struct TaskNode **)ADDRESS_020159C0);
    register u32 flags __asm__("r0");
    u32 previous_flags;
    if (disable != 0) {
        previous_flags = payload->flags;
        flags = 0xfff7;
        flags &= previous_flags;
    } else {
        previous_flags = payload->flags;
        flags = 8;
        flags |= previous_flags;
    }
    payload->flags = flags;
}
