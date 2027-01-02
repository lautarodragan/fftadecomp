/* EraseFlashCartridgeTopBoot: [0x08FE2380, 0x08FE24B4), 308 bytes.  The debug
 * monitor's flash erase for the second flash type (EraseFlashCartridge runs it
 * for command argument 1): the erase of src/debug-monitor/erase_flash_cartridge_bottom_boot.c for a device
 * whose 8 KiB parameter blocks are at the top.  Each of the first 63
 * blocks is a 64 KiB unit of the work area's count; the eight parameter
 * blocks after them make one more unit, and a pass erases at most 71
 * blocks.  The latch is written 0xE2 again once the status reports ready.
 *
 * The source shapes are those of src/engine/08fe2250.c. */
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
} DebugMonitorWork_08FE2380;

extern DebugMonitorWork_08FE2380 DebugMonitorWork asm("g_debugMonitorWork09FE2000");

void EraseFlashCartridgeTopBoot(void)
{
    DebugMonitorWork_08FE2380 *work = &DebugMonitorWork;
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
            *latch = 0xE2;
            if (work->abort) {
                *(vu16 *)work->address = 0xFF;
                return;
            }
            *(vu16 *)work->address = 0xFF;
            if (status & 0x2A) {
                work->error = status;
                break;
            }
            if (block < 63) {
                work->address += 0x10000;
                work->count--;
            } else {
                work->address += 0x2000;
                if (block == 70)
                    work->count--;
            }
            if (++block > 70)
                break;
        }
        if (++pass > 7)
            break;
    }
}
