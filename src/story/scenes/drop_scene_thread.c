/* 0x08122454 DropSceneThread */
#include "story/context/interfaces/08121bdc_scene_context_abi.h"
extern u32 GetSceneThread(u32 slot);
extern void SetSceneThread(u32 slot, u32 handle);


u32 DropSceneThread(u32 handle)
{
    s32 slot;
    for (slot = 0; slot < (s32)SCENE_HANDLE_SLOT_COUNT; ++slot) {
        u32 current = GetSceneThread(slot);
        if (current != 0 && current == handle) {
            SetSceneThread(slot, 0);
            return 1;
        }
    }
    return 0;
}
