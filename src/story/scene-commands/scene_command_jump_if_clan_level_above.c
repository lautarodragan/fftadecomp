/* 0x08123B34 SceneCommandJumpIfClanLevelAbove */
#include "ffta/unsigned_types.h"

extern u8 gSaveData[];

/* Opcode 0x67 adds a delta while the content counter exceeds its threshold. */
u32 SceneCommandJumpIfClanLevelAbove(u16 *scene_counter,
                                          const u8 *command)
{
    const volatile u8 *ram_base = gSaveData;
    u32 content_counter_offset = 0x21b4;

    /* Retail forms the content-counter address from two ROM constants. */
    if (ram_base[content_counter_offset] > command[1]) {
        u16 delta = command[2] | (command[3] << 8);
        *scene_counter = (u16)(*scene_counter + delta);
    }
    return 0x110;
}
