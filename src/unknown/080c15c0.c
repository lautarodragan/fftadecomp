typedef unsigned int u32;
struct BattleActionRecord;
extern struct BattleActionRecord gCurrentBattleActionRecord;
extern void (*const gClearBytes)(void *destination, u32 bytes);

void ClearCurrentBattleActionRecord(void)
{
    gClearBytes(&gCurrentBattleActionRecord, 24);
}
