/* 0x08148740 StepPaletteFadeAtSpeed */
/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations. */

#define StepPaletteFadeAtSpeed StepPaletteFadeAtSpeed
#include "ffta/types.h"

typedef struct {
    u16 unknown_00;
    u16 flags;
    u8 unknown_04[0xC];
    u8 phase;
} UpdateState;

extern void StepPaletteFade(UpdateState *state);

void StepPaletteFadeAtSpeed(UpdateState *state)
{
    if (state->flags & 0x20) {
        if (state->flags & 0x780) {
            state->phase++;
            if (!(state->flags & (0x80 << (state->phase & 3))))
                return;
        } else {
            state->flags ^= 0x40;
            if (state->flags & 0x40)
                return;
        }
    }

    StepPaletteFade(state);
}
