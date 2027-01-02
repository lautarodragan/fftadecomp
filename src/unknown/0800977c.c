#include "ffta/unsigned_types.h"
typedef signed int s32;
typedef void (*ClearBytesFunction)(void *, u32);
struct InitialRosterDefinition {
    u8 preceding[0x438];
    u16 count;
    u16 alignment;
    const struct InitialUnitDefinition *records;
};
struct InitialUnit {
    u8 unknown_00[264];
};
struct InitialUnitDefinition {
    u8 unknown_00[48];
};
struct SaveImage {
    u8 unknown_0000[0x80];
    struct InitialUnit units[24];
    u8 unknown_1940[0x1f64 - 0x1940];
    u32 gold;
    u8 unknown_1f68[0x2185 - 0x1f68];
    u8 started;
    u8 unknown_2186[0x21b4 - 0x2186];
    u8 enabled[9][2];
    u8 unknown_21c6[0x2fc0 - 0x21c6];
    u8 signature[4];
    u8 unknown_2fc4[0x3ca8 - 0x2fc4];
};
extern struct SaveImage gInitialSaveImage;
extern u8 gInitialSecondaryRegion[0x4000];
extern const u8 gInitialSaveTemplate[4];
extern const struct InitialRosterDefinition gInitialRosterDefinition;
extern ClearBytesFunction gClearBytesFunction;
extern u8 gInitializationByte284C;
extern u8 gInitializationByte280C;
extern void SeedRandom(u32 seed);
extern void CopyBytes(void *destination, const void *source, u32 bytes);
extern void EnableFixedJobFlags(void);
extern void InitializePersistentFields099C4(void);
extern void ConstructInitialUnit(void *destination, const void *source, u8 level);
extern void InitializeValuationCategoryPairs(void);
extern int AddInventoryItem(u16 item, u8 quantity);
/* Link existing implementations and real objects; no helper bodies or stubs. */

typedef char initial_definition_count_offset[((u32)&((struct InitialRosterDefinition *)0)->count==0x438)?1:-1];
typedef char initial_definition_records_offset[((u32)&((struct InitialRosterDefinition *)0)->records==0x43c)?1:-1];


void InitializeGameplayState(void)
{
    s32 i;
    u32 count;
    const struct InitialUnitDefinition *definitions;

    gClearBytesFunction(&gInitialSaveImage, sizeof(gInitialSaveImage));
    gClearBytesFunction(gInitialSecondaryRegion, 0x4000);
    SeedRandom(1);
    CopyBytes(gInitialSaveImage.signature, gInitialSaveTemplate, 4);
    EnableFixedJobFlags();
    InitializePersistentFields099C4();

    count = gInitialRosterDefinition.count;
    definitions = gInitialRosterDefinition.records;
    for (i = 0; i < count; ++i)
        ConstructInitialUnit(&gInitialSaveImage.units[i], &definitions[i], 0);
    InitializeValuationCategoryPairs();

    for (i = 0; i < 9; ++i)
        gInitialSaveImage.enabled[i][0] = 1;
    gInitialSaveImage.gold = 5000;
    AddInventoryItem(362, 10);
    AddInventoryItem(367, 4);
    AddInventoryItem(373, 4);
    AddInventoryItem(375, 2);
    gInitializationByte284C = 0;
    gInitializationByte280C = 0;
    gInitialSaveImage.started = 1;
}
