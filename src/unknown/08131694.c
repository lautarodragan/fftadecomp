#include "ffta/unsigned_types.h"
typedef signed short s16;
typedef signed int s32;
typedef struct {u8 unknown[26];u16 amount;} Unit;
typedef struct {Unit *actor;Unit *previous;void *affected;u8 unknown12[26];u16 flags;} EffectContext;
u32 NextRandom(void);
s32 __modsi3(s32,s32);

s32 ScaleTwoStageEffectAmount(EffectContext *context)
    __asm__("EffectAuxiliary_00131694");
s32 ScaleTwoStageEffectAmount(EffectContext *context)
{
    s32 ratio, amount;
    if (context->flags & 16)
        return context->previous->amount;
    ratio = (s16)__modsi3((s16)NextRandom(), 257) + 128;
    amount = context->actor->amount;
    if (context->flags & 16)
        return amount;
    amount = amount * ratio >> 8;
    if (amount < -999)
        amount = -999;
    if (amount > 999)
        amount = 999;
    return ratio * amount >> 8;
}
