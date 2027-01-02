#include "battle/interfaces/0800a06c_bindings.h"

u32 RunBattleEvents(u32 group)
{
    u32 result;
    BeginBattleEvents();
    result = RunBattleEventScript(group, group != 2);
    if (group - 5 <= 1 || group == 3) {
        result = (u8)ResolveBattleResult(result != 0);
        if (result == 2)
            return RunBattleEventScript(7, 1);
    }
    return result;
}
