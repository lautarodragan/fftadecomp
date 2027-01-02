/* 0x08122EC0 SceneCommandQueueScene */
#include "ffta/unsigned_types.h"

struct SaveSceneQueue {
    u8 unknown_0000[0x2194];
    u16 entries[4];
    u8 count;
};
extern struct SaveSceneQueue gSaveData;

/* Opcode 0x1c appends one command halfword to an observed save-image queue.
 * The byte count wraps after 255; the previous count selects the slot. */
u32 SceneCommandQueueScene(void *scene_context, const u8 *command)
{
    u16 value = command[1] | (command[2] << 8);

    gSaveData.entries[gSaveData.count++] = value;
    return 0x110;
}
