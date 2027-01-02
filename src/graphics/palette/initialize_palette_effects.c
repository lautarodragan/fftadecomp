/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/081479DC.c
 * Original SHA-256: 9fb02f345fcb135bb89a2bdc9175740792a2cc4b17586b676c883afd199639a4
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    void *context;
    u32 count;
} RegionState081479DC;

extern void (*gClearBytes[])(void *region, u32 size);
extern u8 gPaletteBuffer[];
extern u8 gPaletteFades[];
extern u8 gPaletteEffectHeap[];
extern RegionState081479DC gPaletteEffects;
extern u8 gPaletteEffectsBusy;
extern void *InitializeHeap(void *region, u32 size);

/* 0x081479DC: 80 bytes; initialize the regions and reset their state. */
void InitializePaletteEffects(void)
{
    gClearBytes[0](gPaletteBuffer, 0x400);
    gClearBytes[0](gPaletteFades, 0x1800);
    gPaletteEffects.context = InitializeHeap(gPaletteEffectHeap, 0x200);
    gPaletteEffects.count = 0;
    gPaletteEffectsBusy = 0;
}
