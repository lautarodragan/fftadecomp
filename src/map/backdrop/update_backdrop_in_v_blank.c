/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801DD68.c
 * Original SHA-256: 43bf69c8e906b0baca1a5c22018083a3d59967775572bffc5815887ea6e78724
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801DD68 UpdateBackdropInVBlank */
#include "map/map.h"

extern u16 gPaletteBuffer[];
extern void CpuSet(const void *source, void *destination, u32 control);

void UpdateBackdropInVBlank(void)
{
    if (gMapGrid.backdrop.number != 0xFF && gMapGrid.backdrop.running != 0) {
        if (gMapGrid.backdrop.changed != 0) {
            CpuSet(gMapGrid.backdrop.source, gBackdropColors, 161);
            gBackdropColors[160] = gBackdropColors[0];
            gMapGrid.backdrop.changed = 0;
        }
        gPaletteBuffer[0] = gBackdropColors[0];
    }
}
