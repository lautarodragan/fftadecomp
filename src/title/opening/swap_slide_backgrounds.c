/* 0x08141480 SwapSlideBackgrounds */
#include "abi/upstream/shubshub/control_flags.h"

/* Swaps the screen-base/priority setup of BG2 and BG3. */
void SwapSlideBackgrounds(u32 swap)
{
    if (swap) {
        gDisplayRegisters.bg2cnt = 0x1200;
        gDisplayRegisters.bg3cnt = 0x1001;
    } else {
        gDisplayRegisters.bg2cnt = 0x1201;
        gDisplayRegisters.bg3cnt = 0x1000;
    }
}
