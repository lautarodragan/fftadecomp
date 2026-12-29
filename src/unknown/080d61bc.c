#include "ffta/types.h"

typedef struct {
    u8 unknown_00[14];
    u8 flags;
} Payload080D61BC;

extern Payload080D61BC *func_08005BFC(void *task);

void func_080D61BC(void *task, u8 enable)
{
    Payload080D61BC *payload = func_08005BFC(task);

    if (enable)
        payload->flags |= 4;
    else
        payload->flags &= 0xFB;
}
