/* 0x08121DE4 GetSceneEffectActor */
typedef unsigned char u8;
typedef unsigned int u32;
struct SceneRoot { u8 unknown000[0x89C]; u32 field_89c; };
extern struct SceneRoot *gStoryScene;
/* Full scene-root field forwarded by the opcode5A controller; identity unknown. */
u32 GetSceneEffectActor(void)
{
 return gStoryScene->field_89c;
}
