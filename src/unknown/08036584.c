typedef unsigned char u8;
typedef unsigned int u32;

struct SceneSelectorSave {
    u8 unknown_0000[0x2e54];
    u8 current : 5;
    u8 flags : 3;
};
extern struct SceneSelectorSave gSaveData;
extern void UpdateSceneSelectorRecordFields(u32 selector_value);

/* Refresh a record, then store the current selector after the five records. */
void UpdateCurrentSceneSelectorValue(u8 selector)
{
    u32 selector1 = selector;
    UpdateSceneSelectorRecordFields(selector);
    gSaveData.current = selector1;
}
