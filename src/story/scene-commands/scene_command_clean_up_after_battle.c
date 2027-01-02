#include "missions/interfaces/08123860_bindings.h"
u32 SceneCommandCleanUpAfterBattle(void *scene, const u8 *command);
u32 SceneCommandCleanUpAfterBattle(void *scene, const u8 *command)
{
    struct StoryCleanupState *cleanup = &gTextContext;
    cleanup->cleanup_flag = 0;
    ClearStoryUnitFlags();
    CommitStoryUnitPropertyFlags();
    CommitOccupiedUnitCountFlag();
    /* Both physical views share the native saved-game state allocation. */
    RefreshStoryUnitValues((void *)((u32)cleanup - 0x2050),24);
    return 0x110;
}
