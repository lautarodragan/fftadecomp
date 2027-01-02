#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
typedef struct {void *actor;u8 unknown04[34];u16 flags;} EffectContext;
u32 NextRandom(void) __asm__("RetailCall_08002804");
s32 SignedRemainder(s32,s32) __asm__("IT03_SignedRemainder");
u32 UnitProperty(void*,u32) __asm__("RetailCall_080c7ea4");
typedef char CheckFlags[(u32)&((EffectContext*)0)->flags==38?1:-1];

u32 VaryUnitPropertyAmount(EffectContext *context)
    __asm__("EffectAuxiliary_0013158C");
u32 VaryUnitPropertyAmount(EffectContext *context)
{
    u32 amount;

    if (context->flags & 16)
        return UnitProperty(context->actor, 20);
    amount = (s16)SignedRemainder((s16)NextRandom(), 257);
    amount += 128;
    amount = UnitProperty(context->actor, 20) * amount >> 8;
    return amount;
}
