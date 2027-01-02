#include "ffta/types.h"

typedef struct {
    u8 unknown_00[12];
    u8 field_0C;
} SceneRoot08121BD0;

extern SceneRoot08121BD0 *gStoryScene;

u8 GetSceneEnd(void)
{
    return gStoryScene->field_0C;
}
