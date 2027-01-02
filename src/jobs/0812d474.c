#include "jobs/interfaces/0812d474_bindings.h"
#include "symbol-map/jobs.h"
u8 CheckActorTargetStateRule(const u8 *actor, const u8 *target, s32 rule) __asm__("CoreContinuation_0012D474");
u8 CheckActorTargetStateRule(const u8 *actor, const u8 *target, s32 rule)
{
    const u16 *categories;
    s32 count;

    switch (rule) {
    case 15:
        count = 3;
        categories = (const u16 *)gActionList49;
        break;
    case 27:
        count = 1;
        categories = (const u16 *)data_083A8482;
        break;
    case 16:
        count = 3;
        categories = (const u16 *)data_083A847C;
        break;
    case 37:
        count = 19;
        categories = (const u16 *)gActionList65;
        break;
    case 7:
        count = 2;
        categories = (const u16 *)data_083A8478;
        break;
    case 9:
        if (!IsPrimaryRosterUnit(target))
            return 1;
        if (gRosterRuleState.value == 0)
            return 0;
        return 1;
    default:
        return 0;
    case 17:
        if (ReadUnitField(target, 7) != 0)
            return 1;
        return 0;
    case 6:
        if (ReadUnitField(target, 38) != 0)
            return 1;
        return 0;
    case 8:
        return HasCompatibleActorTargetChoice(actor, target);
    }
    return HasEquippedItemCategory(target, categories, count);
}
