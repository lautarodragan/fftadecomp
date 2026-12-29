#include "ffta/types.h"

typedef struct {
    u8 unknown_00[7];
    u8 flags;
    u8 unknown_08[8];
    void *handle;
} Payload080D4834;

extern Payload080D4834 *func_08005BFC(void *task);
extern void func_08148518(void *handle);
extern void func_0814852C(void *handle);

/* Sets or clears bit 7 of payload byte +7 and forwards the change to the
 * attached handle (func_08148518 / func_0814852C) when there is one. */
void func_080D4834(void *task, u8 enable)
{
    Payload080D4834 *payload = func_08005BFC(task);

    if (enable) {
        payload->flags |= 0x80;
        if (payload->handle)
            func_08148518(payload->handle);
    } else {
        payload->flags &= 0x7F;
        if (payload->handle)
            func_0814852C(payload->handle);
    }
}
