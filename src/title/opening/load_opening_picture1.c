/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813F794.c
 * Original SHA-256: db847c63c0322de6344eacd2926993a3ba1fa95f2d49a2a9fa38527daa221e5a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"
#include "abi/upstream/shubshub/control_flags.h"

// Complete target [0x0813F794, 0x0813F898): 260 bytes, 87 instructions
// and 16 literal words.

typedef struct {
    u8 unknown_00[0x14];
    u16 *destination;
} Display0813F794;

typedef void (*BufferCopier0813F794)(void *, const void *, u32);

extern void *gTitleWork;
extern BufferCopier0813F794 gCopyBytes[];
extern u16 gPaletteBuffer[][16];
extern Display0813F794 gBackground0;
extern Display0813F794 gBackground3;
extern u8 data_06010000[];
extern const u16 data_089981A0[];
extern const u16 data_08998240[];
extern const u16 data_089987C0[];
extern const u16 data_089992D8[];
extern const u8 data_0896A1AC[];
extern const u8 data_0897A064[];

extern void func_08142250(void *destination, const void *source, u32 size,
                          BufferCopier0813F794 callback);
extern u32 DecompressLz(void *destination, const void *source);
extern void CpuFastSet(const void *, void *, u32);
extern void CopyOpeningMap(const u16 *, u16 *, u16, u8, u16);
extern void FillOpeningMap(void *destination, u16 value, u16 bank);

void LoadOpeningPicture1(void)
{
    BufferCopier0813F794 *copy;
    void *graphics;
    u32 size;

    gDisplayRegisters.bldalpha_lo = 6;
    gDisplayRegisters.bldalpha_hi = 15;
    gDisplayRegisters.bg0hofs = -16;
    gDisplayRegisters.bg0vofs = -40;

    copy = gCopyBytes;
    func_08142250(gPaletteBuffer[0], data_089981A0, 0xA0, copy[0]);
    func_08142250(gPaletteBuffer[25], data_08998240, 0x80, copy[0]);
    func_08142250(gPaletteBuffer[16], data_089987C0, 0xE0, copy[0]);
    func_08142250(gPaletteBuffer[22], &data_089987C0[0x60], 0x20, copy[0]);
    gPaletteBuffer[0][0] = 0;

    graphics = gTitleWork;
    size = DecompressLz(graphics, data_0896A1AC);
    CpuFastSet(graphics, (void *)0x06000000, (size >> 2) & 0x1FFFFF);
    size = DecompressLz(graphics, data_0897A064);
    CpuFastSet(graphics, data_06010000, (size >> 2) & 0x1FFFFF);

    CopyOpeningMap(data_089992D8, gBackground0.destination, 0xF2, 0x16, 0);
    FillOpeningMap(gBackground3.destination, 0x260, 15);
}
