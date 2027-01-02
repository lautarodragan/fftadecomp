/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801DCB8.c
 * Original SHA-256: 47fff5001c22996df405d80bf4ea5bfe8717ce4df894ca36c048bb595a43d0e6
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801DCB8 SetBackdropColors */
#include "map/map.h"

extern u16 gPaletteBuffer[];
extern void CpuSet(const void *source, void *destination, u32 control);

/* colors: 161, which stay where they are until the next VBlank. */
void SetBackdropColors(const u16 *colors)
{
    if (gMapGrid.backdrop.number == 0xFF)
        return;
    if (gMapGrid.backdrop.running) {
        gMapGrid.backdrop.changed = 1;
        gMapGrid.backdrop.source = colors;
        gPaletteBuffer[0] = colors[0];
    } else {
        CpuSet(colors, gBackdropColors, 161);
        gBackdropColors[160] = gBackdropColors[0];
    }
}
