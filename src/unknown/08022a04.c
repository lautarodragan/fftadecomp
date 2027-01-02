/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08022A04.c
 * Original SHA-256: b92072cc4dcaa903590dc1bdeeb235d06e40ee3ef4ca69d3ddb9806e5813c749
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* Target: complete [0x08022A04, 0x08022A9C), 152 bytes. */
typedef void (*BufferCopier)(void *destination, const void *source, u32 size);

extern u8 data_02003CB0[];
extern const u8 data_083AEEA4[];
extern const u8 data_083AF504[];
extern u8 data_06008A40[];
extern u8 data_06012500[];
extern BufferCopier gCopyBytes[];
extern u16 gSpritePalette[];
extern void DecompressLz(void *destination, const void *source);
extern void CpuFastSet(const void *source, void *destination, u32 control);
extern const u8 *func_080CBA3C(u8 index);
extern const u8 *func_080CBA84(u32 index);

void func_08022A04(u8 flags)
{
    if (flags & 1) {
        u8 *buffer = data_02003CB0;

        DecompressLz(buffer, data_083AEEA4);
        CpuFastSet(buffer, data_06008A40, 0x2D0);
        DecompressLz(buffer, data_083AF504);
        CpuFastSet(buffer, data_06012500, 0x80);
    }
    if (flags & 2) {
        BufferCopier *copy = gCopyBytes;
        u16 *palette = gSpritePalette;

        copy[0](palette, func_080CBA3C(0), 0x200);
        palette = gSpritePalette - 0x100;
        copy[0](palette, func_080CBA84(0), 0x200);
    }
}
