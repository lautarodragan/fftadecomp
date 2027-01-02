/* 0x08122D74 SceneCommandShowMap */
#include "ffta/unsigned_types.h"

extern u16 gDisplayRegisters;

u32 SceneCommandShowMap(void *scene_context, const u8 *command)
{
    u16 *shadow;
    u16 value;

    if (command[1] != 0) {
        shadow = &gDisplayRegisters;
        value = 0x0300 | *shadow;
    } else {
        int t3 = *(shadow = &gDisplayRegisters) & 0xfcff;
        do { value = t3; } while (0);
    }
    *shadow = value;
    return 0x110;
}
