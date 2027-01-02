/* 0x08122484 IsSceneThreadRunning */
#include "story/context/interfaces/08121bdc_scene_context_abi.h"
extern u32 GetSceneThread(u32 slot);
extern u32 GetTaskData(u32 handle);


u32 IsSceneThreadRunning(u32 handle_id_argument)
{
    u8 requested_id = (u8)handle_id_argument;
    s32 slot;
    for (slot = 0; slot < (s32)SCENE_HANDLE_SLOT_COUNT; ++slot) {
        u32 handle;
        u32 record;
        s16 record_id;
        handle = GetSceneThread(slot);
        if (handle == 0)
            continue;
        if (requested_id == 0xffu)
            return 1;
        record = GetTaskData(handle);
        record_id = *(s16 *)(u32)(record + 2u);
        if (record_id == requested_id)
            return 1;
    }
    return 0;
}
