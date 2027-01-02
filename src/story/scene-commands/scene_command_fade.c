/* 0x08122BFC SceneCommandFade */
#include "ffta/unsigned_types.h"

extern void StartSceneFade(u32 *scene_context,
                                        const u8 *command,
                                        u32 mode);
extern u8 gTitleResult[];

/*
 * The retail handler checks a global scene halfword before dispatching this
 * command. The field's higher-level meaning is not yet established.
 */
u32 SceneCommandFade(u32 *scene_context, const u8 *command)
{
    u8 *runtime_base = gTitleResult;
    volatile u16 *scene_runtime_state;

    /* Retain the base-plus-offset load used by the retail Thumb routine. */
    scene_runtime_state = (volatile u16 *)(runtime_base + 0x96);

    if (*scene_runtime_state == 3)
        return 0x110;

    StartSceneFade(scene_context, command, 0);
    return 0x115;
}
