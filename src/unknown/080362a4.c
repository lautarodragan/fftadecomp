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
extern u32 GetSceneRecordPixelX(u32 record_index);
extern u32 GetSceneRecordPixelY(u32 record_index);

/* Place a scene record using the observed 20-byte source coordinate table.
 * The selector is one-based. The destination halfwords at +6 and +8 are
 * offset from the table's pixel coordinates by 6 and 4, respectively. */
void InitializeSceneRecordPosition(u32 selector)
{
    u8 slot = selector;

    data_03002810->record->x = GetSceneRecordPixelX((u8)(slot - 1)) + 6;
    data_03002810->record->y = GetSceneRecordPixelY((u8)(slot - 1)) + 4;
}
