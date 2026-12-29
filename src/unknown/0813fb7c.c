/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0813FB7C.c
 * Original SHA-256: febd469a631f9f2d0216b56eb87aea3e440a6b55f0430b891e019cef67ca302c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

extern void func_0814186C(const void *source, void *destination, u32 control);

/* Complete target [0x0813FB7C, 0x0813FBB0), 52 bytes. */
void func_0813FB7C(void *destination, u8 color)
{
    u16 pattern = (color << 12) | (color << 8) | (color << 4) | color;
    /* CpuFill16 supplies one initialized halfword for all 16 transfers. */
    volatile u16 fill = pattern;
    func_0814186C((const void *)&fill, destination, 0x01000010);
}
