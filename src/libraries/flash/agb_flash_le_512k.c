/* 0x08141F2C EraseFlashSector_LE */
/* 0x08141FC8 ProgramByte */
/* 0x08142000 ProgramFlashSector_LE */
/* 0x08142124 VerifyEraseSector_Core */
/* 0x08142148 VerifyEraseSector */
/* agb_flash_le_512k.o of the AGB flash library, [0x08141EB8, 0x08142160).
 * Bodies follow SAT-R/sa2 393357f src/lib/agb_flash/agb_flash_le_512k.c; see
 * include/libraries/flash/agb_flash.h for provenance.  Its tables
 * (le512kMaxTime, DefaultFlash512K, LE39FW512) are read-only data outside
 * this module. */
#include "libraries/flash/agb_flash.h"

u16 EraseFlashChip_LE(void)
{
    u16 result;
    u16 readFlash1Buffer[0x20];

    REG_WAITCNT = (REG_WAITCNT & ~WAITCNT_SRAM_MASK) | gFlash->wait[0];

    FLASH_WRITE(0x5555, 0xAA);
    FLASH_WRITE(0x2AAA, 0x55);
    FLASH_WRITE(0x5555, 0x80);
    FLASH_WRITE(0x5555, 0xAA);
    FLASH_WRITE(0x2AAA, 0x55);
    FLASH_WRITE(0x5555, 0x10);

    SetReadFlash1(readFlash1Buffer);

    result = WaitForFlashWrite(3, FLASH_BASE, 0xFF);

    REG_WAITCNT = (REG_WAITCNT & ~WAITCNT_SRAM_MASK) | WAITCNT_SRAM_8;

    return result;
}

u16 EraseFlashSector_LE(u16 sectorNum)
{
    u16 result;
    u8 *addr;
    u16 readFlash1Buffer[0x20];

    if (sectorNum >= 0x10)
        return 0x80FF;

    REG_WAITCNT = (REG_WAITCNT & ~WAITCNT_SRAM_MASK) | gFlash->wait[0];

    addr = FLASH_BASE + (sectorNum << gFlash->sector.shift);

    FLASH_WRITE(0x5555, 0xAA);
    FLASH_WRITE(0x2AAA, 0x55);
    FLASH_WRITE(0x5555, 0x80);
    FLASH_WRITE(0x5555, 0xAA);
    FLASH_WRITE(0x2AAA, 0x55);
    *addr = 0x30;

    SetReadFlash1(readFlash1Buffer);

    result = WaitForFlashWrite(2, addr, 0xFF);

    REG_WAITCNT = (REG_WAITCNT & ~WAITCNT_SRAM_MASK) | WAITCNT_SRAM_8;

    return result;
}

u16 ProgramByte(u8 *src, u8 *dest)
{
    FLASH_WRITE(0x5555, 0xAA);
    FLASH_WRITE(0x2AAA, 0x55);
    FLASH_WRITE(0x5555, 0xA0);
    *dest = *src;

    return WaitForFlashWrite(1, dest, *src);
}

static u32 VerifyEraseSector_Core(u8 *dest);
static u16 VerifyEraseSector(u8 *dest, u8 *src);

/* Erases the sector (up to 0x51 tries, verified from a RAM copy of
 * VerifyEraseSector_Core), erases it again once or six times, then programs
 * it byte by byte. */
u16 ProgramFlashSector_LE(u16 sectorNum, void *src)
{
    u16 result;
    u8 *dest;
    u16 VerifyEraseSector_Core_Buffer[0x30];
    u16 *funcSrc;
    u16 *funcDest;
    u16 i;
    u8 tryNum;
    u8 erasesToTry;
    u8 j;

    if (sectorNum > 15)
        return 0x80FF;

    /* The library compares the sector count (not the ROM size) with 1 Mbit,
     * so this bank switch never happens on these chips. */
    if (gFlash->sector.count == FLASH_ROM_SIZE_1M) {
        SwitchFlashBank(sectorNum / SECTORS_PER_BANK);
        sectorNum %= SECTORS_PER_BANK;
    }

    dest = FLASH_BASE + (sectorNum << gFlash->sector.shift);
    funcSrc = (u16 *)((s32)VerifyEraseSector_Core ^ 1);
    funcDest = VerifyEraseSector_Core_Buffer;

    i = ((s32)VerifyEraseSector - (s32)VerifyEraseSector_Core);

    while (i != 0) {
        *funcDest++ = *funcSrc++;
        i -= 2;
    }

    tryNum = 0;
    while ((result = EraseFlashSector_LE(sectorNum))
           || (result = VerifyEraseSector(dest, (u8 *)((s32)&VerifyEraseSector_Core_Buffer + 1)))) {
        tryNum++;
        if (tryNum == 0x51)
            return result;
    }

    erasesToTry = 1;
    if (tryNum != 0)
        erasesToTry = 6;

    for (j = 1; j <= erasesToTry; j++)
        EraseFlashSector_LE(sectorNum);

    SetReadFlash1(VerifyEraseSector_Core_Buffer);

    REG_WAITCNT = (REG_WAITCNT & ~WAITCNT_SRAM_MASK) | gFlash->wait[0];
    gFlashNumRemainingBytes = gFlash->sector.size;
    while (gFlashNumRemainingBytes && (result = ProgramByte(src, dest), result == 0)) {
        gFlashNumRemainingBytes--;
        src++, dest++;
    }
    REG_WAITCNT = (REG_WAITCNT & ~WAITCNT_SRAM_MASK) | 3;
    return result;
}

/* Returns the number of bytes left when a non-erased (not 0xFF) byte is
 * found, 0 when the whole sector is erased. */
static u32 VerifyEraseSector_Core(u8 *dest)
{
    u32 sectorNum;
    u8 src;

    for (sectorNum = gFlash->sector.size; sectorNum != 0; sectorNum--) {
        src = *dest++;

        if (src != 0xFF)
            break;
    }
    return sectorNum;
}

static u16 VerifyEraseSector(u8 *dest, u8 *src)
{
    u32 result;

    /* src is the RAM copy of VerifyEraseSector_Core. */
    result = ((u32 (*)(u8 *))((s32)src))(dest);

    if (result != 0)
        return 0x8004;

    return 0;
}
