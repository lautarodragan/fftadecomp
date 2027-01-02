/* 0x08023FD0..0x08024108: complete 312-byte Thumb owner, 111 instructions
 * and the literal pools at 0x08024068 and 0x080240E8.
 * Screen set-up for the mode src/08023F00.c runs (its case 0): clears the
 * table's slots 0 and 1, zeroes both palettes unless flag 0x44 is set,
 * clears the 0x98-byte state, sets the display and blend registers,
 * zeroes the four layers' scroll offsets and three screen blocks, then
 * clears flag 0x44.
 *
 * Each fill is the SDK's CpuFill16 (pret include/gba/macro.h) written out,
 * as src/0810FD78.c writes it (src/0801F80C.c writes CpuFastFill the same
 * way): CpuSet is CpuSet and 0x01000000 is CPU_SET_16BIT |
 * CPU_SET_SRC_FIXED.  The temporaries must be volatile: plain ones are 208
 * bytes off.
 */
#include "abi/upstream/shubshub/headers-d792c2fd6fe78c51-raw/ffta.h" /* Source reuse: shubshub/fftadecomp a36df49823c136dff16ff4dca748caa6d83a113d, src/08023FD0.c; original notices retained, no additional license grant. */
#include "abi/upstream/shubshub/headers-d792c2fd6fe78c51-raw/control_flags.h"

/* The layer records src/08022874.c fills in. */
typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
} DisplayRecord;

typedef void (*BufferInitializer)(void *destination, u32 size);

extern Table gVBlankRoutines;
extern DisplayRecord gBackground0;
extern DisplayRecord gBackground1;
extern DisplayRecord gBackground2;
extern DisplayRecord gBackground3;
extern u8 gTitleResult[];
extern BufferInitializer gClearBytes[];

extern void RemoveRoutine(Table *table, u8 index);
extern u8 func_080C9540(u16 flag);
extern void func_080C9574(u16 flag, u16 enabled);
extern void CpuSet(const void *source, void *destination, u32 control);
extern void func_080294B0(void);
extern void func_0802B630(void);
extern void func_08060DB8(void);
extern void func_08022874(void);
extern void BlackenScreen(void);
extern void func_08022A9C(void);

void func_08023FD0(void)
{
    RemoveRoutine(&gVBlankRoutines, 0);
    RemoveRoutine(&gVBlankRoutines, 1);
    if (!func_080C9540(0x44)) {
        {
            volatile u16 fill = 0;

            CpuSet((const void *)&fill, (void *)0x05000000, 0x01000100);
        }
        {
            volatile u16 fill = 0;

            CpuSet((const void *)&fill, (void *)0x05000200, 0x01000100);
        }
    }
    gClearBytes[0](gTitleResult, 0x98);
    func_080294B0();
    func_0802B630();
    func_08060DB8();
    gDisplayRegisters.display &= 0xF00;
    gDisplayRegisters.display |= 0x40;
    func_08022874();
    if (func_080C9540(0x44)) {
        gDisplayRegisters.bldcnt_lo = 0xBF;
        gDisplayRegisters.bldcnt_hi = 0;
        gDisplayRegisters.bldy_lo = 0x10;
    } else {
        BlackenScreen();
    }
    *gBackground0.horizontal_offset = *gBackground0.vertical_offset = 0;
    *gBackground1.horizontal_offset = *gBackground1.vertical_offset = 0;
    *gBackground2.horizontal_offset = *gBackground2.vertical_offset = 0;
    *gBackground3.horizontal_offset = *gBackground3.vertical_offset = 0;
    {
        volatile u16 fill = 0;

        CpuSet((const void *)&fill, (void *)0x06007000, 0x01000800);
    }
    {
        volatile u16 fill = 0;

        CpuSet((const void *)&fill, (void *)0x06006000, 0x01000800);
    }
    {
        volatile u16 fill = 0;

        CpuSet((const void *)&fill, (void *)0x0600E000, 0x01000800);
    }
    func_08022A9C();
    func_080C9574(0x44, 0);
}
