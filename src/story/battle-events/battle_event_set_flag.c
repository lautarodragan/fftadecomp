/* 0x0800A1BC BattleEventSetFlag */
#include "ffta/unsigned_types.h"
extern void SetGameFlag(u16, u16) ;
void BattleEventSetFlag(void *, const u8 *);
void BattleEventSetFlag(void *context, const u8 *command)
{
    u32 flag = command[1] | (command[2] << 8);
    SetGameFlag(flag, command[3]);
}
