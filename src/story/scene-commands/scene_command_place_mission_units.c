/* 0x081237D0 SceneCommandPlaceMissionUnits */
/* Method-local interface declarations from the frozen build. */
#include "ffta/unsigned_types.h"
struct ScenePopulationContext { u8 unknown_00[160]; u16 placement_bank; u16 unit_bank; };
typedef char UnitBankOffsetCheck[(unsigned)&((struct ScenePopulationContext *)0)->unit_bank == 162 ? 1 : -1];
extern const struct ScenePopulationContext gTextContext;
extern void PlaceMissionUnitsAtRandom(u16 unit_bank, u16 placement_bank);
extern void PlaceMissionUnits(u16 bank);
extern u16 GetCurrentMission(void);
extern u8 ReadSaveByte(u16 index);

u32 SceneCommandPlaceMissionUnits(void *unused_state, const u8 *unused_command);
u32 SceneCommandPlaceMissionUnits(void *unused_state, const u8 *unused_command)
{
    u8 progression_mode;
    u32 result;
    if (gTextContext.unit_bank != 0)
        PlaceMissionUnitsAtRandom(gTextContext.unit_bank, gTextContext.placement_bank);
    else
        PlaceMissionUnits(GetCurrentMission());
    progression_mode = ReadSaveByte(13);
    result = 0x110;
    if (progression_mode == 1)
        result += 10;
    return result;
}
