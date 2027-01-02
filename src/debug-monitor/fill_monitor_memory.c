/* FillMonitorMemory: [0x08FE24B4, 0x08FE2614), 352 bytes.  The debug
 * monitor's memory fill (second monitor program; see
 * include/abi/upstream/shubshub/headers-abf21d825bd8/debug_monitor.h): fills
 * the work area's length of bytes from its address with the low byte of the
 * command argument.  An odd start writes the high byte of its halfword;
 * halfwords then align the address to 32 bytes; 32-byte blocks are filled
 * with words (with bytes in the 0x0E000000 save memory) until a set abort
 * halfword stops the fill with error -1; halfwords and a last low byte
 * finish it.
 *
 * Source shapes the original shows:
 * - the work area is addressed through an integer pointer, not the work
 *   area's symbol: with the symbol the base and the fill byte come out in
 *   each other's registers (r8 and ip);
 * - the 32-byte block size is a local (kept in r7 for the compare, the
 *   byte loop's bound and both steps);
 * - the destination is volatile (each halfword is read back before its
 *   byte is merged). */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;

typedef struct {
    u8 unknown_000[0xB2];
    u16 argument;
    u8 unknown_0B4[4];
    u32 address;
    s32 error;
    u8 unknown_0C0[4];
    u32 length;
    u16 abort;
} DebugMonitorWork_08FE24B4;

#define DEBUG_MONITOR_WORK ((DebugMonitorWork_08FE24B4 *)0x09FE2000)

void FillMonitorMemory(void)
{
    DebugMonitorWork_08FE24B4 *work = DEBUG_MONITOR_WORK;
    u8 value = work->argument;
    u32 length = work->length;
    u32 head;
    u32 word;
    u32 i;
    u32 block;

    work->abort = 0;
    work->error = 0;
    if (work->address & 1) {
        vu16 *pair = (vu16 *)(work->address & ~1);

        *pair = (*pair & 0xFF) | (value << 8);
        work->address++;
        length--;
    }
    head = work->address & 31;
    while (head != 0 && length != 0) {
        *(vu16 *)work->address = value | (value << 8);
        work->address += 2;
        head -= 2;
        length -= 2;
    }
    word = (value << 24) | (value << 16) | (value << 8) | value;
    block = 32;
    while (length >= block) {
        if ((work->address & 0x0F000000) == 0x0E000000) {
            for (i = 0; i < block; i++)
                *(vu8 *)(work->address + i) = value;
        } else {
            ((vu32 *)work->address)[0] = word;
            ((vu32 *)work->address)[1] = word;
            ((vu32 *)work->address)[2] = word;
            ((vu32 *)work->address)[3] = word;
            ((vu32 *)work->address)[4] = word;
            ((vu32 *)work->address)[5] = word;
            ((vu32 *)work->address)[6] = word;
            ((vu32 *)work->address)[7] = word;
        }
        length -= block;
        work->address += block;
        if (work->abort) {
            work->error = -1;
            return;
        }
    }
    while (length > 1) {
        *(vu16 *)work->address = value | (value << 8);
        work->address += 2;
        length -= 2;
    }
    if (length != 0) {
        vu16 *pair = (vu16 *)work->address;

        *pair = (*pair & 0xFF00) | value;
        work->address++;
    }
}
