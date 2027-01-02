/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 1a8ef98ec0da7580594f2600c08727d82376610c
 * Original file: src/0801DB3C.c
 * Original SHA-256: 717eb6ef1ca52d1961da02666d67f2123ac3a36b45cc124d378530284355527d
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801DB3C StartBackdrop */
#include "map/map.h"

extern u16 gPaletteBuffer[];
extern void StartHBlankDma(u8 channel, const void *source, void *destination, u32 control);

/* One halfword at each HBlank, to the background colour. */
void StartBackdrop(void)
{
    if (gMapGrid.backdrop.number != 0xFF) {
        gPaletteBuffer[0] = gBackdropColors[0];
        StartHBlankDma(2, gBackdropColors + 1, (void *)0x05000000, 0x20400001);
        gMapGrid.backdrop.running = 1;
    }
}
