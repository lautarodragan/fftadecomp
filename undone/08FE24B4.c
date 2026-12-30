/* func_08FE24B4: [0x08FE24B4, 0x08FE2614), 352 bytes; unmatched candidate
 * (fresh reconstruction, near-miss lane 2026-12-30): 352 bytes, 17
 * instructions differ, all one register swap: the original keeps the work
 * base in r8 and the fill byte in ip, this source the other way round.
 * The debug monitor's memory fill (command argument's low byte, length at
 * +0xC4): aligns to 32 bytes with halfwords, fills 32-byte blocks with
 * words (bytes in the 0x0E000000 save memory), then halfwords and a last
 * byte; a set abort halfword stops it with error -1.  Uses
 * asm/interfaces/08fe211c.s.  Declaration order, the work access form
 * and the fill byte's type did not change the swap; the label count
 * before it (src/engine/08fe2380.c etc. in one unit) did not either. */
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
} Work;

extern Work DebugMonitorWork asm("g_debugMonitorWork09FE2000");

void func_08FE24B4(void)
{
    Work *work = &DebugMonitorWork;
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
