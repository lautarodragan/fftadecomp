/* agb_flash_mx_512k.o of the AGB flash library, [0x08142160, 0x0814220C).
 * Body follows SAT-R/sa2 393357f src/lib/agb_flash/agb_flash_mx_512k.c; see
 * include/libraries/flash/agb_flash.h for provenance.  Its tables
 * (mx512kMaxTime, paMaxTime, MX29L512, MN63F805MNP) are read-only data
 * outside this module. */
#include "libraries/flash/agb_flash.h"

u16 ProgramFlashSector_MX(u16 sectorNum, void *src)
{
    u16 result;
    u8 *dest;
    u16 readFlash1Buffer[0x20];

    if (sectorNum >= gFlash->sector.count)
        return 0x80FF;

    result = EraseFlashSector_LE(sectorNum);
    if (result != 0)
        return result;

    SetReadFlash1(readFlash1Buffer);

    REG_WAITCNT = (REG_WAITCNT & ~WAITCNT_SRAM_MASK) | gFlash->wait[0];

    gFlashNumRemainingBytes = gFlash->sector.size;
    dest = FLASH_BASE + (sectorNum << gFlash->sector.shift);

    while (gFlashNumRemainingBytes > 0) {
        result = ProgramByte(src, dest);

        if (result != 0)
            break;

        gFlashNumRemainingBytes--;
        src++;
        dest++;
    }
    REG_WAITCNT = (REG_WAITCNT & ~WAITCNT_SRAM_MASK) | 3;

    return result;
}
