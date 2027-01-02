/* 0x08147A2C DisposePaletteEffects */
#include "ffta/types.h"

extern void *gPaletteEffects;
extern void DisposeHeap(void *pool);

/* Releases the pool held at 0x03003C60 and clears the pointer. */
void DisposePaletteEffects(void)
{
    DisposeHeap(gPaletteEffects);
    gPaletteEffects = 0;
}
