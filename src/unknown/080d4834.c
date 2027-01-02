#include "ffta/types.h"

typedef struct {
    u8 unknown_00[7];
    u8 flags;
    u8 unknown_08[8];
    void *handle;
} Payload080D4834;

extern Payload080D4834 *GetTaskData(void *task);
extern void PausePaletteEffect(void *handle);
extern void ResumePaletteEffect(void *handle);

/* Sets or clears bit 7 of payload byte +7 and forwards the change to the
 * attached handle (PausePaletteEffect / ResumePaletteEffect) when there is one. */
void func_080D4834(void *task, u8 enable)
{
    Payload080D4834 *payload = GetTaskData(task);

    if (enable) {
        payload->flags |= 0x80;
        if (payload->handle)
            PausePaletteEffect(payload->handle);
    } else {
        payload->flags &= 0x7F;
        if (payload->handle)
            ResumePaletteEffect(payload->handle);
    }
}
