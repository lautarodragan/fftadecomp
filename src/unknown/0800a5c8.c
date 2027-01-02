typedef unsigned int u32;
extern u32 RunBattleEvents(u32 group);

u32 ResolveBattleNestedGroup(u32 group)
{
    return RunBattleEvents(group);
}
