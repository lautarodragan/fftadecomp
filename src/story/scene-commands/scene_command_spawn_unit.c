/* 0x08123224 SceneCommandSpawnUnit */
typedef unsigned char u8;
typedef unsigned int u32;
extern void SpawnSceneUnit(const u8 *descriptor);

u32 SceneCommandSpawnUnit(void *context, const u8 *command);
u32 SceneCommandSpawnUnit(void *context, const u8 *command)
{
    SpawnSceneUnit(command + 1);
    return 0x110;
}
