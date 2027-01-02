/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813FC8C.c
 * Original SHA-256: 7556d279a400c7ce9c7acd728b0e695885c477cad88a24d9b01b7e6534400a20
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/control_flags.h"

extern u8 *gTitleWork;
extern u8 data_06008000[];
extern u8 data_0899973C[];
extern struct {
    u8 unknown_00[0x14];
    void *destination;
} gBackground0;
extern void CpuFastSet(const void *, void *, u32);
extern void CopyOpeningMap(const void *, void *, u32, u32, u32);

void LoadOpeningTownSecondHalf_Maybe(void)
{
    u8 *base = gTitleWork;
    u32 descriptor = *(u32 *)(base + 0x8000);
    u32 offset = descriptor >> 1;
    CpuFastSet(base + offset, data_06008000 + offset,
                  (descriptor & 0xFFFFFF) >> 3);
    CopyOpeningMap(data_0899973C, gBackground0.destination, 0x180, 12, 0);
    gDisplayRegisters.bg0hofs = -72;
    gDisplayRegisters.bg0vofs = -8;
}
