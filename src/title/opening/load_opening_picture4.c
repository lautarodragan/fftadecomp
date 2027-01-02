/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813F9F8.c
 * Original SHA-256: e3653066bed0b6b9ae7b9ce4a10494292c91072d22340977ae650d6dbc919f12
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"
#include "abi/upstream/shubshub/control_flags.h"

// Complete target [0x0813F9F8, 0x0813FAA0): 168 bytes, 55 instructions
// and 12 literal words.

typedef struct {
    u8 unknown_00[0x14];
    u16 *destination;
} Display0813F9F8;

typedef void (*BufferCopier0813F9F8)(void *, const void *, u32);

extern void *gTitleWork;
extern BufferCopier0813F9F8 gCopyBytes[];
extern u16 gPaletteBuffer[][16];
extern Display0813F9F8 gBackground0;
extern const u16 data_08998380[];
extern const u16 data_089982C0[];
extern const u8 data_0896FC20[];
extern const u16 data_0851B88C[];

extern void func_08142250(void *destination, const void *source, u32 size,
                          BufferCopier0813F9F8 callback);
extern u32 DecompressLz(void *destination, const void *source);
extern void CpuFastSet(const void *, void *, u32);
extern void CopyOpeningMap(const u16 *, u16 *, u16, u8, u16);

void LoadOpeningPicture4(void)
{
    void *graphics;
    BufferCopier0813F9F8 *copy;
    u32 size;

    gDisplayRegisters.bg0hofs = -10;
    gDisplayRegisters.bg0vofs = -40;
    graphics = gTitleWork;
    copy = gCopyBytes;

    func_08142250(gPaletteBuffer[25], data_08998380, 0x60, copy[0]);
    func_08142250(gPaletteBuffer[0], data_089982C0, 0xC0, copy[0]);
    gPaletteBuffer[0][0] = 0;

    size = DecompressLz(graphics, data_0896FC20);
    CpuFastSet(graphics, (void *)0x06000000, (size >> 2) & 0x1FFFFF);
    CopyOpeningMap(data_0851B88C, gBackground0.destination, 0xDD, 0x11, 0);
}
