/* 0x0800977C InitializeGame */
#include "ffta/types.h"
#include "game/state.h"

/* A unit as the ROM describes it; ConstructInitialUnit makes a Unit of it. */
struct UnitDefinition {
    u8 unknown_00[48];
};
struct UnitDefinitions {
    u8 unknown_000[0x438];
    u16 first_units;                /* how many are in the clan at the start */
    u16 unknown_43a;
    const struct UnitDefinition *units;
};
typedef char UnitDefinitionsCheck[((u32)&((struct UnitDefinitions *)0)->units == 0x43C) ? 1 : -1];

extern u8 gSecondSaveArea[0x4000] __asm__("gInitialSecondaryRegion");
extern const Settings gDefaultSettings;
extern const struct UnitDefinitions gUnitDefinitions __asm__("gInitialRosterDefinition");
extern void (*gClearBytes)(void *, u32);
extern u8 gLoadScreenOrigin;
extern u8 gOpeningSkipped;
extern void SetRandomSeed(u32 seed);
extern void memcpy(void *destination, const void *source, u32 bytes);
extern void EnableFixedJobFlags(void);
extern void SetDefaultNames(void);
extern void ConstructInitialUnit(void *destination, const void *source, u8 level);
extern void InitializeCardTraderLikes(void);
extern int AddInventoryItem(u16 item, u8 quantity);

/* At power-on, so this is what a new game starts with. */
void InitializeGame(void)
{
    s32 i;
    u32 count;
    const struct UnitDefinition *units;

    gClearBytes(&gGame, SAVE_BYTES_SUSPEND);
    gClearBytes(gSecondSaveArea, 0x4000);
    SetRandomSeed(1);
    memcpy(&gGame.settings, &gDefaultSettings, 4);
    EnableFixedJobFlags();
    SetDefaultNames();

    count = gUnitDefinitions.first_units;
    units = gUnitDefinitions.units;
    for (i = 0; i < count; ++i)
        ConstructInitialUnit(&gGame.units[i], &units[i], 0);
    InitializeCardTraderLikes();

    for (i = 0; i < 9; ++i)
        gGame.unknown_21b4[i][0] = 1;
    gGame.gil = 5000;
    AddInventoryItem(362, 10);
    AddInventoryItem(367, 4);
    AddInventoryItem(373, 4);
    AddInventoryItem(375, 2);
    gLoadScreenOrigin = 0;
    gOpeningSkipped = 0;
    gGame.unknown_2185 = 1;
}
