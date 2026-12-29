#include "ffta/types.h"

extern u8 data_02015738[];

/* Sets bit 4 of byte +0xAE of the 0x02015738 workspace. */
void func_080C73B0(void)
{
    data_02015738[0xAE] |= 0x10;
}
