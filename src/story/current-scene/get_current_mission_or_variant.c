/* 0x0800A024 GetCurrentMissionOrVariant */
#include "ffta/unsigned_types.h"
struct ContentIndexView {
    u8 unknown_00[160];
    u16 fallback_index;
    u16 preferred_index;
};
extern struct ContentIndexView gTextContext;

u32 GetCurrentMissionOrVariant(void)
{
    u32 index = gTextContext.preferred_index;
    if (index == 0)
        index = gTextContext.fallback_index;
    return index;
}
