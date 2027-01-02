/* 0x08121E1C GetSceneLinkWork */
typedef unsigned char u8;
struct SceneEventRoot { u8 unknown00[0x8d4]; void *field8d4; };
extern struct SceneEventRoot *gStoryScene;
void *GetSceneLinkWork(void);
void *GetSceneLinkWork(void)
{
    return gStoryScene->field8d4;
}
