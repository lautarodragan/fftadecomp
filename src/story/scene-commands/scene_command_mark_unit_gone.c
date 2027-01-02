/* 0x081232A4 SceneCommandMarkUnitGone */
#include "ffta/unsigned_types.h"

typedef struct SceneCommandTarget {
    u8 reserved_00_27[0x28];
    u16 flags_28;
} SceneCommandTarget;

extern SceneCommandTarget *FindSceneUnit(u32 handle);

/* Opcode 0x37 marks the resolved scene command target with flag 0x100. */
u32 SceneCommandMarkUnitGone(u32 *scene_context,
                                         const u8 *command)
{
    SceneCommandTarget *target;

    (void)scene_context;
    target = FindSceneUnit(command[1]);
    if (target != 0)
        target->flags_28 |= 0x100;
    return 0x110;
}

/* Retail stores a zero halfword after the function for four-byte alignment. */
__asm__(".hword 0");
