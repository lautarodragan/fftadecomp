typedef unsigned char u8;
typedef unsigned short u16;
struct BattleStateSnapshot {
    u8 unknown_0000[1148];
    u16 saved_halfword;
    u8 saved_first;
    u8 saved_second;
    u8 current_first;
    u8 current_second;
};
struct BattleStateView {
    u16 restored_halfword;
    u8 unknown_0002[72];
    volatile u8 restored_first;
    volatile u8 restored_second;
    u8 current_first;
    u8 current_second;
};
extern struct BattleStateView gDisplayRegisters;
extern void FreeSnapshot(void *snapshot);

void ReleaseBattleStateSnapshot(struct BattleStateSnapshot *snapshot)
{
    u8 first;
    u8 second;
    gDisplayRegisters.restored_halfword = snapshot->saved_halfword;
    first = snapshot->saved_first;
    gDisplayRegisters.restored_first = first;
    second = snapshot->saved_second;
    gDisplayRegisters.restored_second = second;
    snapshot->current_first = gDisplayRegisters.current_first;
    snapshot->current_second = gDisplayRegisters.current_second;
    FreeSnapshot(snapshot);
}
