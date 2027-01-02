/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/0813FC24.c
 * Original SHA-256: 774fd29b7ee84e3c2a93c0ca288b1ed6a1d2dc324cb1242888fa505e85b9cfcd
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_0000[0x8000];
    u32 packed_size;
    u8 unknown_8004[0xBD4];
    u8 colors[0x1E0];
} Graphics0813FC24;

typedef struct {
    u16 *control;
    u16 *horizontal_offset;
    u16 *vertical_offset;
    u8 unknown_0C;
    u8 unknown_0D;
    u8 *tiles;
    u16 *destination;
} Display0813FC24;

typedef void (*BufferCopier0813FC24)(void *, const void *, u32);
extern Graphics0813FC24 *gTitleWork;
extern Display0813FC24 gBackground2;
extern u8 data_06008000[];
extern const u16 data_08999EEC[];
extern const u8 data_089985C0[];
extern BufferCopier0813FC24 const gCopyBytes[];
extern void CpuFastSet(const void *, void *, u32);
extern void CopyOpeningMap(const u16 *, u16 *, u16, u8, u16);

void ShowOpeningTown(void)
{
    CpuFastSet(gTitleWork, data_06008000,
                  (gTitleWork->packed_size & 0xFFFFFF) >> 3);
    CopyOpeningMap(data_08999EEC, gBackground2.destination, 600, 30, 0);
    gCopyBytes[0](gTitleWork->colors, data_089985C0, 480);
}
