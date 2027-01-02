/* 0x08122DBC SceneCommandSetTalkTime */
#include "ffta/unsigned_types.h"

extern u8 gTextContext[];

/* Opcode 0x10 writes command bytes 1–2 as a halfword at content-state +0xa4. */
u32 SceneCommandSetTalkTime(void *scene_context, const u8 *command)
{
    u8 *state_base;
    u16 value;

    (void)scene_context;
    state_base = gTextContext;
    /* Retail loads the state base before reading either command byte. */
    value = command[1] | (command[2] << 8);
    *(volatile u16 *)(state_base + 0xa4) = value;
    return 0x110;
}
