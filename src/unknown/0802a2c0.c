/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0802A2C0.c
 * Original SHA-256: 17449602208de02fd80fbb0342d8ed6773634b1d80e07b089f63a3ba901640ee
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/control_flags.h"

/* 0x0802A2C0 - 176 bytes including the complete literal pools.
 * Configure window 0 in tile coordinates, or disable an empty window. */
void func_0802A2C0(u8 x, u8 y, u8 width, u8 height)
{
    if (x == 0 && width == 0 && height == 0) {
        gDisplayRegisters.display &= ~0x2000;
        gDisplayRegisters.win0h_hi = 0;
        gDisplayRegisters.win0v_hi = 0;
        gDisplayRegisters.win0h_lo = 0;
        gDisplayRegisters.win0v_lo = 0;
        gDisplayRegisters.winin_lo = 0;
    } else {
        gDisplayRegisters.winout_lo = 0x3F;
        gDisplayRegisters.winin_lo = 0x1F;
        gDisplayRegisters.win0h_hi = x * 8;
        gDisplayRegisters.win0v_hi = y * 8;
        gDisplayRegisters.win0h_lo = (x + width) * 8;
        gDisplayRegisters.win0v_lo = (y + height) * 8;
        gDisplayRegisters.display |= 0x2000;
    }
}
