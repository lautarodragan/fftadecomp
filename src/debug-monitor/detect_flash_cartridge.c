/* DetectFlashCartridge: [0x08FE211C, 0x08FE2250), 308 bytes, pool included.  The
 * debug monitor's flash probe (second monitor program, see
 * include/abi/upstream/shubshub/headers-abf21d825bd8/debug_monitor.h).  It
 * reads the Intel-style identifier (command 0x90, then 0xFF back to read
 * array mode) of each flash bank from 0x08000000 on, counting banks while
 * the maker is 0xB0 and the device code matches, eight banks at most:
 * first 2 MiB banks of device 0x49, then 4 MiB banks of device 0xE2.  The
 * work area receives the type (0 or 1, -1 when neither answered) and the
 * total size.  The halfword at 0x09FE2FFE is written 0xE2 around each
 * command and 0x62 for the identifier read; its meaning is not known.
 *
 * Source shapes the original shows:
 * - the size is counted through a pointer to the caller's local (the
 *   word is stored and reloaded at [sp] on every bank: mov r6, sp);
 * - the latch address is held in a local pointer taken right after the
 *   flash base (its pool load precedes the size store);
 * - the probe returns `*size ? 1 : 0`, which agbcc leaves as a second
 *   test of the constant 1 (movs r0, #1; cmp r0, #0). */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef volatile u16 vu16;

#define FLASH_BASE ((vu16 *)0x08000000)
#define FLASH_LATCH ((vu16 *)0x09FE2FFE)

typedef struct {
    u8 unknown_000[0xB4];
    u16 unknown_0B4;
    u8 unknown_0B6[2];
    u32 flash_size;
    s32 flash_type;
} DebugMonitorWork_08FE211C;

extern DebugMonitorWork_08FE211C DebugMonitorWork asm("g_debugMonitorWork09FE2000");

static inline u32 count_flash_banks(u32 *size, u16 device, u32 bank_bytes)
{
    vu16 *flash = FLASH_BASE;
    vu16 *latch = FLASH_LATCH;
    u32 banks;
    u16 maker;
    u16 id;

    *size = 0;
    banks = 0;
    for (;;) {
        *latch = 0xE2;
        flash[0] = 0x90;
        *latch = 0x62;
        maker = flash[0];
        id = flash[1];
        *latch = 0xE2;
        flash[0] = 0xFF;
        if (maker != 0xB0 || id != device)
            break;
        flash = (vu16 *)((u8 *)flash + bank_bytes);
        *size += bank_bytes;
        if (++banks > 7)
            break;
    }
    return *size ? 1 : 0;
}

void DetectFlashCartridge(void)
{
    DebugMonitorWork_08FE211C *work = &DebugMonitorWork;
    u32 size;

    work->flash_type = -1;
    work->flash_size = 0;
    work->unknown_0B4 = 0;
    if (count_flash_banks(&size, 0x49, 0x200000)) {
        work->flash_type = 0;
        work->flash_size = size;
    } else if (count_flash_banks(&size, 0xE2, 0x400000)) {
        work->flash_type = 1;
        work->flash_size = size;
    }
}
