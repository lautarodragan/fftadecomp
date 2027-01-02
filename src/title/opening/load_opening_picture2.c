/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813F898.c
 * Original SHA-256: 3b76f9d5389f6c471ca17c5f32acc409c47ca170120d109877818478668b9264
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"
#include "abi/upstream/shubshub/control_flags.h"

// Complete target [0x0813F898, 0x0813F934): 156 bytes, 48 instructions
// and 12 literal words.

typedef struct {
    u8 unknown_00[0x14];
    u16 *destination;
} Display0813F898;

typedef void (*BufferCopier0813F898)(void *, const void *, u32);

extern void *gTitleWork;
extern BufferCopier0813F898 gCopyBytes[];
extern u16 gPaletteBuffer[][16];
extern Display0813F898 gBackground0;
extern const u16 data_08998120[];
extern const u16 data_089980A0[];
extern const u8 data_0896D5C0[];
extern const u16 data_08998FE0[];

extern void func_08142250(void *destination, const void *source, u32 size,
                          BufferCopier0813F898 callback);
extern u32 DecompressLz(void *destination, const void *source);
extern void CpuFastSet(const void *, void *, u32);
extern void CopyOpeningMap(const u16 *, u16 *, u16, u8, u16);

void LoadOpeningPicture2(void)
{
    BufferCopier0813F898 *copy;
    void *graphics;
    u32 size;

    gDisplayRegisters.bg0hofs = -32;
    gDisplayRegisters.bg0vofs = -40;

    copy = gCopyBytes;
    func_08142250(gPaletteBuffer[25], data_08998120, 0x20, copy[0]);
    func_08142250(gPaletteBuffer[0], data_089980A0, 0x80, copy[0]);
    gPaletteBuffer[0][0] = 0;

    graphics = gTitleWork;
    size = DecompressLz(graphics, data_0896D5C0);
    CpuFastSet(graphics, (void *)0x06000000, (size >> 2) & 0x1FFFFF);
    CopyOpeningMap(data_08998FE0, gBackground0.destination, 0xAA, 10, 0);
}
