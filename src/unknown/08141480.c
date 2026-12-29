#include "abi/upstream/shubshub/control_flags.h"

/* Swaps the screen-base/priority setup of BG2 and BG3. */
void func_08141480(u32 swap)
{
    if (swap) {
        g_control_flags_03000940.bg2cnt = 0x1200;
        g_control_flags_03000940.bg3cnt = 0x1001;
    } else {
        g_control_flags_03000940.bg2cnt = 0x1201;
        g_control_flags_03000940.bg3cnt = 0x1000;
    }
}
