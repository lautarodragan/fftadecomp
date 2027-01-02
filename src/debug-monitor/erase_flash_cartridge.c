#include "abi/upstream/shubshub/headers-abf21d825bd8/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/08FE2614.c; SHA256 0893795eb34ce7704f2f83f988c3f4c7d3346e4b46732ee8bcd23a35ba0b96f5; original notices retained. Local adaptation: hex dump removed from a comment. */
#include "abi/upstream/shubshub/headers-abf21d825bd8/debug_monitor.h"

extern void EraseFlashCartridgeBottomBoot(void);
extern void EraseFlashCartridgeTopBoot(void);

/* Complete [0x08FE2614, 0x08FE2636): 34 bytes, 13 instructions and one
 * literal word.
 */

/* The debug monitor's flash erase: runs one of its two Intel-style block
 * erase routines (0x20 then 0xD0 per block at 0x08FE22C6/0x08FE22CC, status
 * polled with 0x70) by the host command's argument (see debug_monitor.h),
 * EraseFlashCartridgeBottomBoot for 0 and EraseFlashCartridgeTopBoot for 1, and does nothing for any
 * other value. */
void EraseFlashCartridge(void)
{
    switch (DBG_CMD_ARG) {
    case 0:
        EraseFlashCartridgeBottomBoot();
        break;
    case 1:
        EraseFlashCartridgeTopBoot();
        break;
    }
}
