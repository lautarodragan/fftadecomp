/* 0x08125624 RemoveSceneUnit */
/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
typedef signed char s8;
struct Unit {u8 gap[40];u16 flags;u8 tail[222];};
struct Reference {u32 unknown;struct Unit *unit;};
extern struct Unit gUnits[];
extern struct Unit gSecondary[];
extern void (*gClearBytes)(void *,u32);
extern void *GetContentContext(void);
extern void *FindRecord(void *,void *);
extern void *RemoveRecord(void *);
extern struct Unit *FindUnitById(u32);
extern struct Unit *FindNumberedUnit(u32);
extern struct Reference *GetSceneActorSlot(u8);
extern void ClearTrampoline(void *,u32,void (*)(void *,u32));


static inline struct Unit *FindMarkedUnit(void)
{
    struct Unit *unit = gUnits;
    int index;
    for (index = 0; index <= 23; index++,unit++) {
        if (unit->flags & 0x400) return unit;
    }
    return 0;
}

void RemoveSceneUnit(u8 selector)
{
    struct Unit *unit;
    struct Unit *scan;
    struct Reference *reference;
    int index;
    if (selector == 255) {
        unit = FindMarkedUnit();
    } else if ((s8)selector < 0) unit = FindNumberedUnit(selector);
    else unit = FindUnitById(selector);
selected:
    RemoveRecord(FindRecord(GetContentContext(),unit));
    if ((s8)selector < 0) {
        reference = GetSceneActorSlot(selector);
        if (reference->unit == unit) reference->unit = 0;
    }
    if ((u32)unit >= (u32)gSecondary) gClearBytes(unit,264);
}
