#include "ffta/unsigned_types.h"


extern u8 *GetTaskData(u8 *object);
void RemainingBand43_000DF964(u8 *object, u32 value) __asm__("RemainingBand43_000DF964");

void RemainingBand43_000DF964(u8 *object, u32 value)
{
    u16 narrowed = (u16)value;
    u8 *payload = GetTaskData(object);
    *(u16 *)(payload + 20) = narrowed;
}
