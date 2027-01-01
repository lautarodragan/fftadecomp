#include "ffta/unsigned_types.h"
struct EffectRateContext { u8 unknown_00[38]; u16 flags; };
typedef char FlagsOffset[((u32)&((struct EffectRateContext *)0)->flags == 38) ? 1 : -1];

u32 ReadEffectFlagRateSlot7(struct EffectRateContext *context)
    __asm__("EffectAuxiliary_001310E4");
u32 ReadEffectFlagRateSlot7(struct EffectRateContext *context)
{
    if (!(context->flags & 2))
        return 0;
    return 100;
}
