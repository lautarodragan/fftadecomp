#include "ffta/types.h"

typedef struct {
    u8 unknown_00[16];
    s32 value;
} Payload080D6220;

extern Payload080D6220 *func_08005BFC(void *task);

void func_080D6220(void *task, s16 value)
{
    func_08005BFC(task)->value = value;
}
