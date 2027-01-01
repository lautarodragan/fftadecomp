typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct SceneSelectorRecord {
    u8 candidate : 5;
    u8 flags : 3;
    u8 unknown_1[5];
} __attribute__((packed));
struct SceneSelectorSave {
    u8 unknown_0000[0x2e36];
    struct SceneSelectorRecord records[5];
};
extern struct SceneSelectorSave gSaveData;
extern u32 FindSceneSelectorFieldSlot(u32 selector_value);
extern u32 GetSceneSelectorCandidateIfUnused(u32 selector_value,
                                              u32 field_type);

/* Refresh a selected six-byte record while preserving its upper flag bits. */
void UpdateSceneSelectorRecordFields(u8 selector, u32 unused_fallback)
{
    s32 record_index = (s32)FindSceneSelectorFieldSlot(selector);
    s32 type;

    if (record_index < 0)
        return;
    for (type = 0; type < 4; type++) {
        u32 candidate = GetSceneSelectorCandidateIfUnused(selector, type + 1);
        if (candidate != 0)
            gSaveData.records[record_index].candidate = candidate;
    }
}
