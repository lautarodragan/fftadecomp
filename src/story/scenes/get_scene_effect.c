/* 0x08121DBC GetSceneEffect */
#include "story/context/interfaces/08121bdc_scene_context_abi.h"


u32 GetSceneEffect(void)
{
    u32 root = *SCENE_ROOT_POINTER_ADDRESS;
    return *(volatile u32 *)(u32)(root + SCENE_TASK_CONTEXT_OFFSET);
}
