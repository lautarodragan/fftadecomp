#include "ffta/unsigned_types.h"

struct SceneRecord {
    u8 unknown_00[6];
    u16 x;
    u16 y;
};
struct SceneState {
    void *unknown_00;
    struct SceneRecord *record;
};

extern struct SceneState *data_03002810;
extern u32 GetSceneSelectorValueByIndex(u32 selector);
extern u32 GetSceneRecordPixelX(u32 record_index);
extern u32 GetSceneRecordPixelY(u32 record_index);

/* Resolve a one-based selector before writing the current scene position.
 * Retail reads the selector three times: once for the gate and once per
 * coordinate. */
u32 TryInitializeSceneRecordPosition(u32 selector)
{
    u8 slot = (u8)selector;

    if ((u8)GetSceneSelectorValueByIndex(slot) != 0) {
        data_03002810->record->x = GetSceneRecordPixelX((u8)(GetSceneSelectorValueByIndex(slot) - 1)) + 6;
        data_03002810->record->y = GetSceneRecordPixelY((u8)(GetSceneSelectorValueByIndex(slot) - 1)) + 4;
        return 1;
    }
    return 0;
}
