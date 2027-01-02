typedef unsigned char u8;
typedef unsigned int u32;

struct SceneSlot { u8 flag_0 : 1; u8 unknown_0_1 : 7; u8 unknown_1[2]; u8 selector; u8 unknown_4[48]; };
struct SceneState { u8 unknown_000[0x7b8]; struct SceneSlot slots[6]; };
extern struct SceneState *gSceneSelectorState __asm__("data_03002810");

u32 TestSceneSelectorState(u32 selector_value, u32 selector_mode)
{
    u8 selector = selector_value;
    int index;

    if (selector == 0)
        return 0;
    if (selector_mode == 1) {
        if (gSceneSelectorState->slots[0].selector == selector - 1)
            return 1;
        return 0;
    }
    if (selector_mode != 0)
        selector_mode = 1;
    for (index = selector_mode; index <= 5; index++) {
        if (gSceneSelectorState->slots[index].flag_0
            && gSceneSelectorState->slots[index].selector == selector - 1)
            return 1;
    }
    return 0;
}
