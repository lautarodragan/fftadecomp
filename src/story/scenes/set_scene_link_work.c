/* 0x08121E08 SetSceneLinkWork */
typedef unsigned char u8;
struct SceneUnitContext {
    u8 unknown_000[0x8d4];
    void *unit_record_group;
};
extern struct SceneUnitContext *gStoryScene;

void *SetSceneLinkWork(void *group);
void *SetSceneLinkWork(void *group)
{
    gStoryScene->unit_record_group=group;
    return group;
}
