#include "battle/interfaces/0800a564_bindings.h"

/* Inferred alias: BranchScriptForUnit13AndTransactionValue. */
void BattleEventJumpIfAbility320(struct NestedScriptContext *context, const u8 *command)
{
    if (FindUnitPoolRecordById(13) != 0 &&
        gEwramBase.transaction_value_3c9c == 320) {
        u32 displacement = command[1] | (command[2] << 8);
        /* The dispatcher adds descriptor length after this halfword update. */
        context->pc = displacement + context->pc;
    }
}
