/* 0x0812397C SceneCommandPlayEffect */
#include "ffta/unsigned_types.h"

extern void PlaySceneEffect(u32 handle_index);

/* Opcode 0x5a dispatches the command's one-based handle index. */
u32 SceneCommandPlayEffect(u32 *scene_context,
                                              const u8 *command)
{
    (void)scene_context;
    PlaySceneEffect((u16)(command[1] - 1));
    return 0x110;
}

/* Retail stores a zero halfword after this function for four-byte alignment. */
__asm__(".hword 0");
