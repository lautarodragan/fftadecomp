/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0813DAFC.c
 * Original SHA-256: 92f4827d4d0b2990b807a74af24dec286a16738a07a22ab781e6030f140a520a
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct PaletteTransition PaletteTransition;

extern void SetPaletteFadePhases(PaletteTransition *transition, u8 enabled, u8 index);
extern void FreePaletteEffectWhenDone(PaletteTransition *transition);

void SlowOpeningFade(PaletteTransition *transition)
{
    SetPaletteFadePhases(transition, 1, 0);
    SetPaletteFadePhases(transition, 1, 1);
    SetPaletteFadePhases(transition, 1, 2);
    SetPaletteFadePhases(transition, 1, 3);
    FreePaletteEffectWhenDone(transition);
}
