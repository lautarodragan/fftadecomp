#include "ffta/types.h"

extern u8 data_020101F8[];

/* Sets bit 1 and clears bit 2 of the flag byte at 0x020156A7. */
void func_080C1550(void)
{
    data_020101F8[0x54AF] |= 2;
    data_020101F8[0x54AF] &= ~4;
}
