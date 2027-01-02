/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0813FCF0.c
 * Original SHA-256: 4ceb1242e2888c37993501fb07595e3af134f0de76aaf62809d6b8e2542ba751
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"

// Complete target [0x0813FCF0, 0x0813FD78): 136 bytes, 41 instructions.

typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 unknown_0C;
    u8 unknown_0D;
    u8 *tiles;
    u16 *destination;
} DisplayRecord;

typedef void (*BufferCopier)(void *, const void *, u32);
extern u8 *gTitleWork;
extern u16 gPaletteBuffer[];
extern DisplayRecord gBackground1;
extern BufferCopier const gCopyBytes[];
extern const u16 data_08998140[];
extern const u8 data_0896BDEC[];
extern u8 data_06002400[];
extern const u16 data_08999134[];
extern u32 DecompressLz(void *destination, const void *source);
extern void CpuFastSet(const void *, void *, u32);
extern void CopyOpeningMap(const u16 *, u16 *, u16, u8, u16);

void LoadOpeningPicture5(void)
{
    u8 *buffer;
    u32 size;

    gDisplayRegisters.bg1hofs = -136;
    gDisplayRegisters.bg1vofs = -16;
    buffer = gTitleWork;
    gCopyBytes[0](gPaletteBuffer + 0x60, data_08998140, 0x60);
    gPaletteBuffer[0] = 0;
    size = DecompressLz(buffer, data_0896BDEC);
    CpuFastSet(buffer, data_06002400, (size & 0x7FFFFF) >> 2);
    CopyOpeningMap(data_08999134, gBackground1.destination, 210, 15, 0);
}
