#include "ffta/types.h"

extern u8 data_020084D8;

/* Bit 0 of the gate byte at 0x020084D8 (func_08141514 stores it). */
u32 func_081414F0(void)
{
    return data_020084D8 & 1;
}
