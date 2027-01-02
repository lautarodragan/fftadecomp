/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0813F604.c
 * Original SHA-256: 7ed383d4d43c5c4b64b9b56ea1b562ffd2abea0db2b2e62cad91707fd9c5ba87
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// Complete target [0x0813F604, 0x0813F794): 400 bytes, 156 instructions
// and 24 literal words.

typedef struct {
    u8 unknown_0000[0x1120];
    u8 tiles_1120[0x6EE0];
    u32 packed_size;
    u8 unknown_8004[0xBD4];
    u16 palettes[24][16];
} Graphics0813F604;

typedef struct {
    u8 unknown_00[0x14];
    u16 *destination;
} Display0813F604;

typedef void (*BufferCopier0813F604)(void *, const void *, u32);

extern Graphics0813F604 *gTitleWork;
extern BufferCopier0813F604 gCopyBytes[];
extern u16 data_03003B20[][16];
extern Display0813F604 gBackground0;
extern Display0813F604 gBackground2;
extern Display0813F604 gBackground3;
extern u8 data_06008000[];
extern u8 data_06010000[];
extern u8 data_06016440[];
extern const u16 data_089983E0[];
extern const u16 data_089987C0[];
extern const u16 data_089987A0[];
extern const u16 data_089994BC[];
extern const u16 data_08999A3C[];
extern const u8 data_089710B4[];
extern const u8 data_08979748[];
extern const u8 data_0897A064[];
extern const u8 data_08974834[];

extern void func_08142250(void *destination, const void *source, u32 size,
                          BufferCopier0813F604 callback);
extern u32 DecompressLz(void *destination, const void *source);
extern void CpuFastSet(const void *, void *, u32);
extern void CpuSet(const void *, void *, u32);
extern void CopyOpeningMap(const u16 *, u16 *, u16, u8, u16);
extern void FillOpeningMap(void *destination, u16 value, u16 bank);

void LoadOpeningTown(void)
{
    Graphics0813F604 *graphics = gTitleWork;
    /* One local for the copier passed to all seven func_08142250 calls, as
     * in src/0813BB04.c and src/08135D6C.c.  The ROM loads its address
     * straight after graphics. */
    BufferCopier0813F604 *copy = gCopyBytes;
    u32 size;

    func_08142250(graphics->palettes[0], data_089983E0, 0x1E0,
                  copy[0]);
    func_08142250(gTitleWork->palettes[16], data_089987C0, 0xE0,
                  copy[0]);
    func_08142250(data_03003B20[0], &data_089987C0[0x60], 0x20,
                  copy[0]);
    func_08142250(gTitleWork->palettes[22], &data_089987C0[0x60], 0x20,
                  copy[0]);
    func_08142250(gTitleWork->palettes[23], &data_089987C0[0x60], 0x20,
                  copy[0]);

    size = DecompressLz(graphics, data_089710B4);
    CpuFastSet(graphics, data_06008000, (size >> 2) & 0x1FFFFF);
    CopyOpeningMap(data_089994BC, gBackground0.destination, 320, 10, 0);

    DecompressLz(graphics, data_08979748);
    CpuFastSet(graphics, data_06016440, 0x448);
    CpuSet(graphics->tiles_1120, (void *)0x06000000, 0x540);
    CopyOpeningMap(data_08999A3C, gBackground2.destination, 600, 30, 0);

    func_08142250(gTitleWork->palettes[15], data_089987A0, 0x1E,
                  copy[0]);
    size = DecompressLz(graphics, data_0897A064);
    CpuFastSet(graphics, data_06010000, (size >> 2) & 0x1FFFFF);
    func_08142250(data_03003B20[9], data_089987A0, 0x20, copy[0]);

    FillOpeningMap(gBackground3.destination, 0x260, 15);
    graphics = gTitleWork;   /* the ROM reloads it into graphics' register */
    gTitleWork->packed_size = DecompressLz(graphics, data_08974834);
}
