/* 0x081235A8 SceneCommandLoadPath */
#include "ffta/unsigned_types.h"
extern u8 LoadScenePath(u16 path_id, u8 slot);
u32 SceneCommandLoadPath(void *unused_context, const u8 *command)
{
    u16 path_id = command[1] | (command[2] << 8);
    u8 slot = command[3];
    LoadScenePath(path_id, slot);
    return 0x110;
}
