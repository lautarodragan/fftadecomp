#include "ffta/unsigned_types.h"

extern u16 data_03000940;

u32 SetBackgroundLayersFromCommand(void *scene_context, const u8 *command)
{
    u16 *shadow;
    u16 value;

    if (command[1] != 0) {
        shadow = &data_03000940;
        value = 0x0300 | *shadow;
    } else {
        int t3 = *(shadow = &data_03000940) & 0xfcff;
        do { value = t3; } while (0);
    }
    *shadow = value;
    return 0x110;
}
