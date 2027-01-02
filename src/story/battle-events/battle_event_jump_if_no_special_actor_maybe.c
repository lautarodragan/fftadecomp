#include "battle/interfaces/0800a5a0_bindings.h"
void BattleEventJumpIfNoSpecialActor_Maybe(struct NestedEmptyUnitContext *context,
    const struct NestedEmptyUnitCommand *command);
void BattleEventJumpIfNoSpecialActor_Maybe(struct NestedEmptyUnitContext *context,
    const struct NestedEmptyUnitCommand *command)
{
    if (!CountEligibleScriptUnits(GetContentConsumerContext()))
        context->script_pc += command->skip_low | (command->skip_high << 8);
}
