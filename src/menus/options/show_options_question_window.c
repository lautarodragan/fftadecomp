/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080096E0.c
 * Original SHA-256: cff38cb278470dc00b82a2931a20fc40e8b00a0ab63382730db3e77abcd0bad4
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

void ShowOptionsQuestionWindow(void)
{
    gDisplayRegisters.winout_lo = 63;
    gDisplayRegisters.winin_lo = 31;
    gDisplayRegisters.win0h_hi = 16;
    gDisplayRegisters.win0v_hi = 16;
    gDisplayRegisters.win0h_lo = 224;
    gDisplayRegisters.win0v_lo = 64;
    gDisplayRegisters.display |= 0x2000;
}
