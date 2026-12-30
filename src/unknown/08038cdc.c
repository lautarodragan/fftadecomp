typedef unsigned char u8;
typedef unsigned int u32;
extern const u8 SceneSelectorCategoryTable[];
u32 GetOriginalSceneSelectorCategory(u32 selector) asm("Remaining38_00038CDC");
u32 GetOriginalSceneSelectorCategory(u32 selector)
{
    u32 shifted_selector = selector << 24;
    return SceneSelectorCategoryTable[(shifted_selector >> 22) - 4];
}
