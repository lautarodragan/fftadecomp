#define ADDRESS_02000080 0x02000080

#ifndef GAMEPLAY_INITIALIZATION_INTERFACES_H
#define GAMEPLAY_INITIALIZATION_INTERFACES_H
#include "ffta/unsigned_types.h"
typedef void (*ClearBytesFunction)(void *, u32);
struct InitialRosterDefinition {
    u8 preceding[0x438];
    u16 count;
    u16 alignment;
    const u8 *records;
};
extern u8 gInitialSaveImage[0x3ca8];
extern u8 gInitialSecondaryRegion[0x4000];
extern u8 gInitialUnitRecords[];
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
#endif


void InitializeGameplayState(void)
{
    u32 count;
    u32 ordinal;
    u32 unit_offset;
    const u8 *initial_definition;
    u32 zero;

    {
        ClearBytesFunction *clear = &gClearBytesFunction;
        u8 *save;
        /* Two original object definitions; both are consumed by the clears. */
        save = gInitialSaveImage;
        (*clear)(save, 0x3ca8);
        (*clear)(gInitialSecondaryRegion, 0x4000);
        SeedRandom(1);
        save += 0x2fc0;
        CopyBytes(save, gInitialSaveTemplate, 4);
    }
    EnableFixedJobFlags();
    InitializePersistentFields099C4();

    count = gInitialRosterDefinition.count;
    {
        const u8 *records = gInitialRosterDefinition.records;
        initial_definition = records;
    }
    ordinal = 0;
    if (ordinal < count) {
        const u8 *definition = initial_definition;
        /* The template cursor starts only after the empty-roster guard. */
        unit_offset = 0;
        do {
            register u32 unit_address asm("r0") = ADDRESS_02000080;
            u32 stride;
            asm("" : "+r"(unit_address));
            unit_address = unit_offset + unit_address;
            /* Numeric byte-address phase precedes its pointer consumption. */
            ConstructInitialUnit((u8 *)unit_address, definition, 0);
            definition += 48;
            stride = 264;
            unit_offset += stride;
            ++ordinal;
        } while (ordinal < count);
    }
    InitializeValuationCategoryPairs();

    {
        u32 enabled = 1;
        u8 *save;
        register int remaining asm("r5");
        u32 field_offset;
        u8 *flag;
        /* Reconstruct the fresh persistent base and actual descending stores. */
        save = gInitialSaveImage;
        remaining = 8;
        field_offset = 0x21c4;
        flag = save + field_offset;
        do {
            *flag = enabled;
            flag -= 2;
            --remaining;
        } while (remaining >= 0);

        zero = 0;
        {
            u32 resource_offset = 0x1f64;
            u32 *resource;
            resource = (u32 *)(save + resource_offset);
            *resource = 5000;
        }
        AddInventoryItem(362, 10);
        AddInventoryItem(367, 4);
        AddInventoryItem(373, 4);
        AddInventoryItem(375, 2);
        gInitializationByte284C = zero;
        gInitializationByte280C = zero;
        {
            u32 final_offset = 0x2185;
            u8 *final_flag;
            final_flag = save + final_offset;
            *final_flag = 1;
        }
    }
}
