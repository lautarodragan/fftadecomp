#include "battle/interfaces/0800a2f0_bindings.h"
void BattleEventJumpIfUnitTurn(struct NestedUnitValueContext *context,
    const struct NestedUnitValueCommand *command);
void BattleEventJumpIfUnitTurn(struct NestedUnitValueContext *context,
    const struct NestedUnitValueCommand *command)
{
    u8 *unit = FindSceneUnit(command->unit_selector);
    if (unit) {
        struct CurrentScriptUnit *current = GetContentContextPointerAt4();
        /* The role of this unit byte is still unresolved. */
        if (current->unit == unit && current->unit[0x101] == command->expected_unit_value)
            context->script_pc += command->skip_low | (command->skip_high << 8);
    }
}
