typedef unsigned char u8;
extern unsigned char gBattleNodeWorkspace[];
extern void CollectJudgePointAwards(void *workspace, void *record, u8 record_state, u8 mode);

void ApplyBattleRecordToWorkspace(void *ignored_node, void *record, u8 record_state, u8 mode)
{
    CollectJudgePointAwards(gBattleNodeWorkspace, record, record_state, mode);
}
