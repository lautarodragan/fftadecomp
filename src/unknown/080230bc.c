#ifndef ROSTER_PROGRESSION_RESET_INTERFACES_H
#define ROSTER_PROGRESSION_RESET_INTERFACES_H
#include "ffta/unsigned_types.h"
struct UnitRecord;
extern u8 gProgressionResetSave[];
extern void ClearFlaggedRosterStatuses(void);
extern void UpdateRosterProgressFlags(void);
extern void WriteSaveByte(u16 index,u8 value);
extern void SetGameFlag(u16 flag,u16 value);
extern void ResetUnitBattleFields(struct UnitRecord *,int count);
extern void ResetSerialTimerIrq(void);
extern void QueuePersistentContentRequest(u16 identifier);
extern void CopySaveHalfword2194To2192AndSetFlag21F(void);

#endif

/* The numeric save-field and request labels remain neutral. Each initialized
 * address/constant below is consumed by an original store; the empty operands
 * retain their observed definition stages without adding instructions. */
void ResetRosterAndProgressionState(void)
{
    u32 t5 = 0x3C24;
    *(u32 *)(gProgressionResetSave + t5) = 0;
    *(u16 *)(gProgressionResetSave + 0x219E) = 0;
    *(u16 *)(gProgressionResetSave + 0x3C28) = 0;
    *(u8 *)(gProgressionResetSave + 0x3C2A) = 0;
    ClearFlaggedRosterStatuses();
    UpdateRosterProgressFlags();
    WriteSaveByte(13,0);
    WriteSaveByte(8,0);
    SetGameFlag(64,0);
    ResetUnitBattleFields((struct UnitRecord *)(gProgressionResetSave + 0x80),24);
    ResetSerialTimerIrq();
    QueuePersistentContentRequest(167);
    CopySaveHalfword2194To2192AndSetFlag21F();
}
