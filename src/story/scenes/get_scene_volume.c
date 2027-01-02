/* 0x08121D34 GetSceneVolume */
typedef unsigned char u8;
typedef unsigned int u32;
struct SceneRoot { u8 unknown00[16]; u32 saved_runtime_control; };
extern struct SceneRoot *gStoryScene;
/* The initializer snapshots a byte here, but this ABI returns the full word. */
u32 GetSceneVolume(void)
{
 return gStoryScene->saved_runtime_control;
}
