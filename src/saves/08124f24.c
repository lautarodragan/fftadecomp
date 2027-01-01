#include "ffta/unsigned_types.h"
typedef signed int s32;
struct SceneRuntimeView { u8 unknown_00[148]; u16 flags; };
struct SaveProgressionView { u8 unknown_00[0x1f6c]; u16 counter; };
extern u8 SceneProgressionUnitBytes[] __asm__("g_state_02000080");
extern struct SceneRuntimeView gSceneRuntime __asm__("gSceneRuntimeBase");
extern struct SaveProgressionView gSaveProgression __asm__("gSaveData");
typedef char CounterOffset[((u32)&((struct SaveProgressionView*)0)->counter==0x1f6c)?1:-1];
extern void WriteSaveByte(u16,u8);
extern void SetGameFlag(u16,u16);
extern u8 ReadSaveByte(u16);
extern void RefreshProgressionContentPool(void);






void ApplySceneModeFourProgression(void) __asm__("CoreMutationDependency_00124F24");
void ApplySceneModeFourProgression(void)
{
    WriteSaveByte(6, 1);
    if (!(gSceneRuntime.flags & 128)) {
        u8 *unit;
        s32 index;

        SetGameFlag(69, 1);
        if (gSaveProgression.counter <= 65534)
            ++gSaveProgression.counter;
        if (gSaveProgression.counter == 10 || gSaveProgression.counter == 20)
            SetGameFlag(59, 1);
        RefreshProgressionContentPool();
        unit = SceneProgressionUnitBytes;
        for (index = 0; index < 24; index++, unit += 264) {
            if (unit[4] != 0) {
                if (unit[240] != 0)
                    --unit[240];
                if (ReadSaveByte(13) != 1) {
                    if (*(u16 *)(unit + 40) & 1)
                        *(u16 *)(unit + 40) |= 128;
                }
                unit[257] = 0;
            }
        }
    }
}
