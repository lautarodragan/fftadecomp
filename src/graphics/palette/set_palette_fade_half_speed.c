/* 0x081486C8 SetPaletteFadeHalfSpeed */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define SetPaletteFadeHalfSpeed SetPaletteFadeHalfSpeed
#include "ffta/types.h"

typedef struct {
    u16 unknown_00;
    u16 flags;
} FlaggedObject;

void SetPaletteFadeHalfSpeed(FlaggedObject *object, u8 enabled, u8 flag40)
{
    if (enabled) {
        object->flags |= 0x20;
        if (flag40) {
            object->flags |= 0x40;
        } else {
            object->flags &= ~0x40;
        }
    } else {
        object->flags &= ~0x20;
        object->flags &= ~0x40;
    }
}
