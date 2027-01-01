#include "ffta/unsigned_types.h"

struct SceneState {
    u8 unknown_0000[0x2192];
    u16 scene;
    u8 unknown_2194[0x1a96];
    u8 visits;
};
extern struct SceneState EwramSceneState;
extern const u8 *LookupSceneScriptRecord(u32);
extern u32 UnsignedRemainder(u32,u32);

u32 RemapSceneTextVariant(u16 code) __asm__("Remaining38_00009A90");
static inline u16 Helper1(u16 code)
{
    return 255 & (code - 240);
}

u32 RemapSceneTextVariant(u16 code)
{
    if ((255 & code) > 239)
        return Helper1(code) & 255;
    if (LookupSceneScriptRecord(EwramSceneState.scene)[2] == 61) {
        u32 count = EwramSceneState.visits;

        if (count != 0)
            count = (u16)(count - 1);
        count = (u16)UnsignedRemainder(count, 10);
        return (u16)(code + 24 * count);
    }
    return code;
}
