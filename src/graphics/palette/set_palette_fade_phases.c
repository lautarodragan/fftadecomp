/* 0x08148704 SetPaletteFadePhases */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define SetPaletteFadePhases SetPaletteFadePhases
#include "ffta/types.h"

typedef struct {
    u16 unknown_00;
    u16 flags;
} FlaggedObject;

void SetPaletteFadePhases(FlaggedObject *object, u8 enabled, u8 index)
{
    if (enabled) {
        object->flags |= 0x20;
        object->flags |= 0x80u << index;
    } else {
        object->flags &= ~0x20;
        object->flags &= ~0x780;
    }
}
