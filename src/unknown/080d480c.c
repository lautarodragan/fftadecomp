#include "ffta/types.h"

typedef struct {
    u8 unknown_00[6];
    u8 value;
} Payload080D480C;

extern Payload080D480C *func_08005BFC(void *task);

void func_080D480C(void *task, u16 value)
{
    func_08005BFC(task)->value = value;
}
