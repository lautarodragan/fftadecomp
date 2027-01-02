#include "ffta/unsigned_types.h"
typedef signed int s32;

struct CategoryChoices {
    u8 selected;
    u8 entries[6];
    u8 count;
};

struct ItemDefinition {
    u8 unknown00[12];
    u8 availability;
    u8 unknown0d[19];
};

extern u8 ClassifyValueByTens(u16 value);
extern u8 GetInventoryItemClass(u16 item);
/* The caller reloads the already narrowed selector as a full SP word.
 * The existing callee consumes its LOW8; do not narrow this value again. */
extern u16 ReadItemAdjustmentEntry(u32 selector, u32 index);
extern u8 CountStatusRecordsWithBits0And1(void);
struct SaveState {
    u8 unknown0000[0x1f6c];
    u16 progress;
};
extern const struct SaveState gSaveRam;
extern const struct ItemDefinition gItemDefinitions[];
extern const u8 gCategoryChoicesByClass_08393B40[];



void BuildShopCategoryChoices(struct CategoryChoices *, u8)
    __asm__("SceneTaskDependency_0006ED30");

/* Each class is appended once; the class indexes returned by
 * GetInventoryItemClass are stored unchecked. */
void BuildShopCategoryChoices(struct CategoryChoices *choices, u8 selector)
{
    u8 present[6];
    u8 availability;
    u32 class_five;
    u16 index;
    u16 first;
    u16 count;
    u8 stage;

    stage = ClassifyValueByTens(gSaveRam.progress);
    availability = 16;
    if (stage == 1)
        availability = 32;
    else if (stage > 1)
        availability = 64;

    choices->count = 0;
    class_five = 0;
    for (index = 0; index <= 5; ++index)
        present[index] = 0;

    first = 1;
    count = 361;
    for (index = first; index < count + first; ++index) {
        if (gItemDefinitions[index].availability & availability)
            present[GetInventoryItemClass(index)] = 1;
    }

    for (index = 0; index <= CountStatusRecordsWithBits0And1(); ++index) {
        u16 item = ReadItemAdjustmentEntry(selector, (u8)index);

        if (item != 0) {
            if (GetInventoryItemClass(item) == 5)
                class_five = 1;
            present[GetInventoryItemClass(item)] = 1;
        }
    }

    for (index = 0; index <= 5; ++index) {
        if (present[index] == 1) {
            choices->entries[choices->count] = gCategoryChoicesByClass_08393B40[index];
            ++choices->count;
        }
    }

    if (class_five == 0) {
        first = 362;
        count = 14;
        for (index = first; index < count + first; ++index) {
            if (gItemDefinitions[index].availability & availability) {
                choices->entries[choices->count] = 5;
                ++choices->count;
                return;
            }
        }
    }
}
