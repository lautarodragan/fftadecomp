/* 0x0800A4EC BattleEventJumpIfInAreaAgain */
#include "abi/interfaces/0800a490_bindings.h"
extern void BattleEventJumpIfInArea(ScriptContext *,const SceneSkipCommand *);
/* Original nested opcode13 delegates the authored scene-slot condition and PC skip.
 * Existing helper policy and save selector are reused without reinterpretation. */
void BattleEventJumpIfInAreaAgain(ScriptContext *context,const SceneSkipCommand *command)
{
 BattleEventJumpIfInArea(context,command);
}
