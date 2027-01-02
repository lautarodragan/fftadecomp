/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0804DE8C.c
 * Original SHA-256: 52b0722fc854cf914cfadbf449f7f46c3c0e61adcde3d8b7e9266da32b77d512
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

typedef struct {
    u8 unknown_00[12];
    u8 width;
    u8 height;
    u8 unknown_0e[6];
    u16 *destination;
} Display0804DE8C;

extern Display0804DE8C gBackground3;
extern void CpuSet(const void *source, void *destination, u32 control);

/* Complete body 0x0804DE8C..0x0804DF08: 124 bytes including literal pool. */
void func_0804DE8C(void)
{
    u16 zero;
    gDisplayRegisters.display &= 0xF7FF;
    gDisplayRegisters.bldcnt_lo = (gDisplayRegisters.bldcnt_hi = 0);
    gDisplayRegisters.bldalpha_lo = (gDisplayRegisters.bldalpha_hi = 0);
    zero = 0;
    CpuSet(&zero, gBackground3.destination,
        (gBackground3.width * gBackground3.height) | 0x01000000);
    gDisplayRegisters.bldcnt_lo = 0x48;
    gDisplayRegisters.bldcnt_hi = 0x33;
    gDisplayRegisters.bldalpha_lo = 14;
    gDisplayRegisters.bldalpha_hi = 9;
}
