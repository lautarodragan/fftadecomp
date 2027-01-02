#ifndef FFTA_MISSION_C02_HELPERS_H
#define FFTA_MISSION_C02_HELPERS_H

#include "ffta/types.h"

extern void CallR2Trampoline(void *destination, u32 length, u32 callback);
extern void InitializeBattleUnitRecord(void *destination, const void *source,
                                      u32 length, u32 callback);
extern u32 C02_GetCE8A8(void);
extern u32 C02_GetCED2C(void);
extern u32 C02_ExpiredStateZero(void *payload);
extern void C02_ExpiredStateFollowup(void *payload, u32 value);
extern u32 NextRandom(void);
extern s32 __modsi3(s32 dividend, s32 divisor);
extern u32 GetGameFlag(u16 flag);
extern void SetGameFlag(u16 flag, u16 value);
extern u32 ResolveSceneSelectorByte(u8 index);

extern volatile const u32 gClearBytes;
extern volatile const u32 gCopyBytes;
#define CLEAR_CALLBACK_WORD (gClearBytes)
#define COPY_CALLBACK_WORD (gCopyBytes)

#endif
