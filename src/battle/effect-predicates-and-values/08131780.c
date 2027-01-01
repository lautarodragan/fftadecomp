#include "abi/interfaces/0813091c_bindings.h"

u32 ReadEffectCurrentLessTenth(volatile EffectRuleContext *context)
{
    void *target;

    if ((u8)EffectTargetGateCDA4C(context->target)) return 0;

    if (EffectHalf(target = context->target, 24) <= 1) return 1;

    {
        u32 value;
        u16 current;
        u16 tenth;

        current = EffectHalf(target, 24);

        do {
            u32 quotient = EffectUnsignedQuotient(current, 10);
            tenth = quotient;
        } while (0);
        current = value = current;
        if (tenth == 0) tenth = 1;
        return value - tenth;
    }
}
