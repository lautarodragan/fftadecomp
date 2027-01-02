/* 0x08125560 ReleaseBattleAfterScene */
#define ADDRESS_0200F3AC 0x0200f3ac

extern void ReleaseNullableManagedWorkBuffer(void **buffer_cell);
extern void ReleasePublishedBattleRuntime(void);
extern void FinishBattleSceneTasks(void);

void ReleaseBattleAfterScene(void);
void ReleaseBattleAfterScene(void)
{
    ReleaseNullableManagedWorkBuffer((void **)ADDRESS_0200F3AC);
    ReleasePublishedBattleRuntime();
    FinishBattleSceneTasks();
}
