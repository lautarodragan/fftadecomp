/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08022CD4.c
 * Original SHA-256: dff6248c1803ddca5a31a825358ef95cdd52885cb0da23946ccdf57a023741f7
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

extern u8 data_0200F3D4[];

extern void BlackenScreen(void);
extern void InitializeLine16(void *state, s16 first, s16 second, s16 third,
                          s16 duration);

/* Complete [0x08022CD4, 0x08022D48): 116 bytes. */
void func_08022CD4(u16 duration, u8 mode)
{
    switch (mode) {
    case 15:
        BlackenScreen();
        InitializeLine16(data_0200F3D4, 16, 0, 0, (s16)duration);
        break;
    case 16:
        gDisplayRegisters.bldcnt_lo = 255;
        gDisplayRegisters.bldcnt_hi = 0;
        gDisplayRegisters.bldy_lo = 0;
        InitializeLine16(data_0200F3D4, 0, 0, 16, (s16)duration);
        break;
    }
}
