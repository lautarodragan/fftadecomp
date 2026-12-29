#include "ffta/types.h"

typedef struct {
    u8 unknown_00[12];
    u8 field_0C;
} SceneRoot08121BD0;

extern SceneRoot08121BD0 *data_020159CC;

u8 func_08121BD0(void)
{
    return data_020159CC->field_0C;
}
