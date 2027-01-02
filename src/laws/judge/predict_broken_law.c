/* Imported from https://github.com/shubshub/fftadecomp, commit ce9961e68f9b1895829cf0e982d911f5959c1cd2; src/0813569C.c; SHA256 c7023d2371594c31ce12668b6b7fccd18ad237472738c8f68fd687bb464466ea; original notices retained. */
/* 0x0813569C PredictBrokenLaw */
#include "laws/functions.h"
typedef short s16;
typedef int s32;

extern s32 GetEquippedWeapons(const Unit *unit, u16 *items) __asm__("func_0812F0D8");
extern s32 EstimateAmount(const Unit *actor, const Unit *target, u16 ability, u16 weapon,
                          u16 attribute, u16 mode) __asm__("func_08130200");

/* As FindBrokenLaw for an action that did not happen yet. */
u8 PredictBrokenLaw(const Unit *actor, const Unit *target, u16 ability, u32 reaction_argument)
{
    u8 reaction = reaction_argument;
    u16 weapons[2];
    int i;

    if (!GetEquippedWeapons(actor, weapons))
        weapons[0] = 0;

    for (i = 0; i < gGame.battle.law_count; i++) {
        if (ActionMatchesLaw(actor, target, ability, reaction, 0,
                             EstimateAmount(actor, target, ability, weapons[0], 0, 2), 0,
                             &gLaws[gGame.battle.laws[i]]))
            return i + 1;
    }
    return 0;
}
