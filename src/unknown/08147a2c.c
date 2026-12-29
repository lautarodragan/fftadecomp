#include "ffta/types.h"

extern void *data_03003C60;
extern void func_0800718C(void *pool);

/* Releases the pool held at 0x03003C60 and clears the pointer. */
void func_08147A2C(void)
{
    func_0800718C(data_03003C60);
    data_03003C60 = 0;
}
