/* 0x08133598 EffectChangeLaws */
#include "abi/interfaces/08131dec_bindings.h"

void EffectChangeLaws(volatile ApplicationContext *context)
{
    s32 choice;
    if (context->flags & 16) return;
    choice = __modsi3((s16)NextRandom(), 20);
    SetLawsOfTheDay((u8)choice);
}
