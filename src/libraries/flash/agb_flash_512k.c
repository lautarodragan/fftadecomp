/* 0x08141E30 WaitForFlashWrite512K_Common */
/* agb_flash_512k.o of the AGB flash library, [0x08141D9C, 0x08141EB8).
 * Bodies follow SAT-R/sa2 393357f src/lib/agb_flash/agb_flash_512k.c; see
 * include/libraries/flash/agb_flash.h for provenance.  gSetup512KInfos
 * (LE39FW512, MN63F805MNP, MX29L512, DefaultFlash512K) is at 0x0836CE38,
 * after the "FLASH512_V130" version string. */
#include "libraries/flash/agb_flash.h"

/* Identifies the chip by its maker/device ID and installs its routines;
 * returns 0 when a known chip was found (else the default 512K setup). */
u16 IdentifyFlash(void)
{
    u16 result;
    u16 flashId;
    const struct FlashSetupInfo *const *setupInfo;

    REG_WAITCNT = (REG_WAITCNT & ~WAITCNT_SRAM_MASK) | WAITCNT_SRAM_8;

    flashId = ReadFlashId();

    setupInfo = gSetup512KInfos;
    result = 1;

    for (;;) {
        if ((*setupInfo)->type.ids.separate.makerId == 0)
            break;

        if (flashId == (*setupInfo)->type.ids.joined) {
            result = 0;
            break;
        }

        setupInfo++;
    }

    ProgramFlashSector = (*setupInfo)->programFlashSector;
    EraseFlashChip = (*setupInfo)->eraseFlashChip;
    EraseFlashSector = (*setupInfo)->eraseFlashSector;
    WaitForFlashWrite = (*setupInfo)->WaitForFlashWrite;
    gFlashMaxTime = (*setupInfo)->maxTime;
    gFlash = &(*setupInfo)->type;

    return result;
}

/* Polls until the written byte reads back; on timeout returns
 * 0xC000 | phase (and resets Macronix chips). */
u16 WaitForFlashWrite512K_Common(u8 phase, u8 *addr, u8 lastData)
{
    u16 result = 0;
    u8 status;

    StartFlashTimer(phase);

    while ((status = PollFlashStatus(addr)) != lastData) {
        if (gFlashTimeoutFlag) {
            if (PollFlashStatus(addr) == lastData)
                break;

            if (gFlash->ids.separate.makerId == 0xC2)
                FLASH_WRITE(0x5555, 0xF0);

            result = phase | 0xC000u;
            break;
        }
    }

    StopFlashTimer();

    return result;
}
