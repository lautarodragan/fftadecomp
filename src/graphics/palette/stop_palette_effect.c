/* 0x08148498 StopPaletteEffect */
#include "graphics/palette_effects.h"

/* gPaletteEffects. The address itself gives the original code. */
#define PALETTE_EFFECTS ((PaletteEffectList *)0x03003C60)

extern PaletteEffect *GetPaletteEffect(PaletteEffect *);
extern void FreeMemory(void *heap, PaletteEffect *);

/* ORIGINAL BUG: there may be no next effect. See docs/original-bugs.md. */
void StopPaletteEffect(PaletteEffect *handle)
{
    PaletteEffect *effect;
    PaletteEffect *previous, *next;
    PaletteEffectList *effects;

    effect = GetPaletteEffect(handle);
    if (!effect)
        return;
    previous = effect->previous;
    next = effect->next;
    if (previous) {
        previous->next = next;
        next->previous = previous;
        effects = PALETTE_EFFECTS;
    } else {
        effects = PALETTE_EFFECTS;
        effects->first = next;
        next->previous = previous;
    }
    FreeMemory(effects->heap, effect);
}
