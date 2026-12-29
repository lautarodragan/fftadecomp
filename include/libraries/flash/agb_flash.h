/* Nintendo AGB 512 Kbit flash library ("FLASH512_V130", string at 0x0836CE28).
 *
 * Layouts and function bodies follow the public decompilation of the same SDK
 * library in SAT-R/sa2 (commit 393357f7c9d46b5c10b6c41a57b80fe3b58f3c8d,
 * include/lib/agb_flash/flash_internal.h and src/lib/agb_flash/ sources), which
 * carries no license file; its authorship is retained and no license grant
 * is inferred.  FFTA links the library's prebuilt objects, which were compiled
 * at -O1: every function of the four objects matches at -O1, none at -O2.
 *
 * The library's variables (EWRAM 0x0200F360.., IWRAM 0x03005E40..) and its
 * read-only setup tables (0x0836CE28..) are outside the code modules; they
 * are declared here and bound to their original addresses by the modules'
 * asm/interfaces supplements. */
#ifndef FFTA_LIBRARIES_FLASH_AGB_FLASH_H
#define FFTA_LIBRARIES_FLASH_AGB_FLASH_H

#include "ffta/types.h"

typedef volatile u8 vu8;
typedef volatile u16 vu16;

#define REG_TMCNT(n) (*(vu16 *)(0x04000100 + ((n) * 4)))
#define REG_IE (*(vu16 *)0x04000200)
#define REG_IF (*(vu16 *)0x04000202)
#define REG_WAITCNT (*(vu16 *)0x04000204)
#define REG_IME (*(vu16 *)0x04000208)

#define INTR_FLAG_TIMER0 (1 << 3)
#define WAITCNT_SRAM_8 (3 << 0)
#define WAITCNT_SRAM_MASK (3 << 0)

#define FLASH_ROM_SIZE_1M 131072
#define SECTORS_PER_BANK 16
#define FLASH_BASE ((u8 *)0x0E000000)
#define FLASH_WRITE(addr, data) ((*(vu8 *)(FLASH_BASE + (addr))) = (data))

struct FlashSector {
    u32 size;
    u8 shift;
    u16 count;
    u16 top;
};

struct FlashType {
    u32 romSize;
    struct FlashSector sector;
    u16 wait[2];
    union {
        struct {
            u8 makerId;
            u8 deviceId;
        } separate;
        u16 joined;
    } ids;
};

struct FlashSetupInfo {
    u16 (*programFlashSector)(u16, void *);
    u16 (*eraseFlashChip)(void);
    u16 (*eraseFlashSector)(u16);
    u16 (*WaitForFlashWrite)(u8, u8 *, u8);
    const u16 *maxTime;
    struct FlashType type;
};

/* agb_flash.o variables */
extern u8 gFlashTimeoutFlag;
extern u8 (*PollFlashStatus)(u8 *);
extern u16 (*WaitForFlashWrite)(u8 phase, u8 *addr, u8 lastData);
extern u16 (*ProgramFlashSector)(u16 sectorNum, void *src);
extern const struct FlashType *gFlash;
extern u16 gFlashNumRemainingBytes;
extern u16 (*EraseFlashChip)(void);
extern u16 (*EraseFlashSector)(u16 sectorNum);
extern const u16 *gFlashMaxTime;

/* agb_flash_512k.o read-only data */
extern const struct FlashSetupInfo *const gSetup512KInfos[];

void SwitchFlashBank(u8 bankNum);
u16 ReadFlashId(void);
void FlashTimerIntr(void);
u16 SetFlashTimerIntr(u8 timerNum, void (**intrFunc)(void));
void StartFlashTimer(u8 phase);
void StopFlashTimer(void);
u8 ReadFlash1(u8 *addr);
void SetReadFlash1(u16 *dest);
void ReadFlash_Core(u8 *src, u8 *dest, u32 size);
void ReadFlash(u16 sectorNum, u32 offset, void *dest, u32 size);
u32 VerifyFlashSector_Core(u8 *src, u8 *tgt, u32 size);
u32 VerifyFlashSector(u16 sectorNum, u8 *src);
u32 VerifyFlashSectorNBytes(u16 sectorNum, u8 *src, u32 n);
u32 ProgramFlashSectorAndVerify(u16 sectorNum, u8 *src);
u32 ProgramFlashSectorAndVerifyNBytes(u16 sectorNum, void *dataSrc, u32 n);

u16 IdentifyFlash(void);
u16 WaitForFlashWrite512K_Common(u8 phase, u8 *addr, u8 lastData);

u16 EraseFlashChip_LE(void);
u16 EraseFlashSector_LE(u16 sectorNum);
u16 ProgramByte(u8 *src, u8 *dest);
u16 ProgramFlashSector_LE(u16 sectorNum, void *src);

u16 ProgramFlashSector_MX(u16 sectorNum, void *src);

#endif
