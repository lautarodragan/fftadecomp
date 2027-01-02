/* EraseFlashCartridgeBottomBoot: [0x08FE2250, 0x08FE237E), 302 bytes, then one alignment
 * halfword.  The debug monitor's flash erase for the first flash type
 * (EraseFlashCartridge runs it for command argument 0; see
 * include/abi/upstream/shubshub/headers-abf21d825bd8/debug_monitor.h and
 * src/debug-monitor/detect_flash_cartridge.c).  Starting at 0x08000000 it erases the number of
 * 64 KiB units in the work area's count with Intel-style block erase
 * commands (0x20, 0xD0), polling the status register (0x70) until bit 7
 * reports ready.  The first eight blocks are 8 KiB parameter blocks that
 * together make one unit; after them each block is a 64 KiB unit.  A status
 * with an error bit (0x2A) is kept as the error and ends the erase; a set
 * abort halfword ends it after the current block.  Each pass erases at most
 * 39 blocks, and at most eight passes run.
 *
 * Source shapes the original shows:
 * - the status is a volatile local (cleared, then written and read at [sp]);
 * - the pass counter is spilled: the error is cleared from its stack word;
 * - the abort test returns from inside the block loop after putting the
 *   flash back in read-array mode, a second copy of that store. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile u16 vu16;

#define FLASH_BASE 0x08000000
#define FLASH_LATCH ((vu16 *)0x09FE2FFE)

typedef struct {
    u8 unknown_000[0xB4];
    u16 count;
    u8 unknown_0B6[2];
    u32 address;
    u32 error;
    u8 unknown_0C0[8];
    u16 abort;
} DebugMonitorWork_08FE2250;

extern DebugMonitorWork_08FE2250 DebugMonitorWork asm("g_debugMonitorWork09FE2000");

void EraseFlashCartridgeBottomBoot(void)
{
    DebugMonitorWork_08FE2250 *work = &DebugMonitorWork;
    vu16 *latch = FLASH_LATCH;
    u32 pass;
    u32 block;
    vu16 status;

    pass = 0;
    work->abort = 0;
    work->error = 0;
    work->address = FLASH_BASE;
    while (work->count != 0 && work->error == 0) {
        for (block = 0; work->count != 0 && work->error == 0; ) {
            status = 0;
            *latch = 0xE2;
            *(vu16 *)work->address = 0x20;
            *(vu16 *)work->address = 0xD0;
            do {
                *latch = 0xE2;
                *(vu16 *)work->address = 0x70;
                *latch = 0x62;
                status = *(vu16 *)work->address;
            } while (!(status & 0x80));
            if (work->abort) {
                *(vu16 *)work->address = 0xFF;
                return;
            }
            *(vu16 *)work->address = 0xFF;
            if (status & 0x2A) {
                work->error = status;
                break;
            }
            if (block < 8) {
                work->address += 0x2000;
                if (block == 7)
                    work->count--;
            } else {
                work->address += 0x10000;
                work->count--;
            }
            if (++block > 38)
                break;
        }
        if (++pass > 7)
            break;
    }
}
