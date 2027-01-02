/* 0x08122FB8 SceneCommandPlaceClanUnit */
typedef unsigned char u8;
typedef unsigned int u32;

extern void PlaceSceneUnitOnStartTile(u32 selector, u32 value);

/* Opcode 0x21 forwards its two argument bytes to an observed scene helper. */
u32 SceneCommandPlaceClanUnit(void *scene_context, const u8 *command)
{
    u32 selector = command[1];
    u32 value = command[2];

    (void)scene_context;
    PlaceSceneUnitOnStartTile(selector, value);
    return 0x110;
}
