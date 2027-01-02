/* 0x08003888 ResetGameModeStack */
#include "ffta/unsigned_types.h"
#define ADDRESS_0836D4B8 0x0836d4b8
#define ADDRESS_030034C0 0x030034c0
#define ADDRESS_030034D0 0x030034d0
#define ADDRESS_030034B8 0x030034b8

#include "engine/game_mode.h"

extern void CallR2Trampoline(void *destination, u32 length, u32 target);

/* Back to the logo, whatever was there. */
void ResetGameModeStack(void)
{
    const u32 *clear_routine = (const u32 *)ADDRESS_0836D4B8;
    GameModeEntry *nodes = (GameModeEntry *)ADDRESS_030034C0;
    u32 clear_target = *clear_routine;

    CallR2Trampoline(nodes, 16, clear_target);
    {
        volatile u8 *flag = (volatile u8 *)ADDRESS_030034D0;
        GameModeEntry *volatile *head;
        /* Keep the flag address load before the head address load. */
        head = (GameModeEntry *volatile *)ADDRESS_030034B8;
        *flag = 1;
        *head = nodes;
        clear_target = *clear_routine;
        CallR2Trampoline(nodes, 8, clear_target);
        (*head)->mode = MODE_LOGO;
    }
}
