#include "ffta/types.h"

typedef struct {
    u8 unknown_00[4];
    u8 flags;
} BlendPayload;

extern BlendPayload *func_08005BFC(void *task);

/* Set or clear bit 0 / bit 1 of payload byte +4. */
void func_080D3F34(void *task, u8 enable)
{
    BlendPayload *payload = func_08005BFC(task);

    if (enable)
        payload->flags |= 1;
    else
        payload->flags &= 0xFE;
}

void func_080D3F5C(void *task, u8 enable)
{
    BlendPayload *payload = func_08005BFC(task);

    if (enable)
        payload->flags |= 2;
    else
        payload->flags &= 0xFD;
}
