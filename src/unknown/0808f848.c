#include "ffta/unsigned_types.h"
struct BattlePhaseSnapshot {
    u8 unknown_0000[656];
    void *owned_allocation;
    u8 unknown_0660[60];
    void *owned_payload;
    u16 saved_first, saved_second;
    u8 saved_byte_first, saved_byte_second, saved_byte_third, saved_byte_fourth;
};
struct RestoredBattleState {
    u16 flags;
    u8 unknown_0002[16];
    volatile u16 first;
    volatile u16 second;
    u8 unknown_0022[52];
    volatile u8 byte_first, byte_second, byte_third, byte_fourth;
};
extern struct RestoredBattleState gDisplayRegisters;
extern void FreeBattleAllocation(void *allocation);
extern void ReleaseOwnedPayload(void *allocation);

void ReleaseBattlePhaseSnapshot(struct BattlePhaseSnapshot *snapshot)
{
    if (snapshot->owned_allocation != 0)
        FreeBattleAllocation(snapshot->owned_allocation);
    ReleaseOwnedPayload(snapshot->owned_payload);
    gDisplayRegisters.byte_first = snapshot->saved_byte_first;
    gDisplayRegisters.byte_second = snapshot->saved_byte_second;
    gDisplayRegisters.byte_third = snapshot->saved_byte_third;
    gDisplayRegisters.byte_fourth = snapshot->saved_byte_fourth;
    gDisplayRegisters.first = snapshot->saved_first;
    gDisplayRegisters.second = snapshot->saved_second;
    gDisplayRegisters.flags |= 1024;
    FreeBattleAllocation(snapshot);
}
