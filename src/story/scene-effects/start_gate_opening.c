/* 0x0812B7D0 StartGateOpening */
#include "ffta/unsigned_types.h"
extern u32 AddSceneTask(void (*callback)(void), u32 bytes, void *event, void *parent);
extern void UpdateGateOpening(void);
void StartGateOpening(u8 *context, u32 value);
void StartGateOpening(u8 *context, u32 value)
{
    u32 event[7];
    event[1] = (u32)context;
    ((u16 *)event)[10] = value;
    AddSceneTask(UpdateGateOpening, 176, event, 0);
}
