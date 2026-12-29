#include "ffta/types.h"

typedef struct {
    u32 unknown_00;
    void *object;
} Payload080D9A5C;

extern Payload080D9A5C *func_08005BFC(void *task);
extern void func_0800DB0C(void *object, u8, u8, u8, u8, u8, u8);

/* Forwards six parameter bytes to func_0800DB0C for the payload's object. */
void func_080D9A5C(void *task, const u8 *params)
{
    func_0800DB0C(func_08005BFC(task)->object, params[0], params[1], params[2],
                  params[3], params[4], params[5]);
}
