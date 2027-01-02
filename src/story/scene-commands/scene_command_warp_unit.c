/* 0x08123A08 SceneCommandWarpUnit */
typedef unsigned char u8;
typedef unsigned int u32;

extern void StartUnitWarp(void *scene_context, u32 value);

/* Opcode 0x5f forwards command byte 1 to its scene-state helper. */
u32 SceneCommandWarpUnit(void *scene_context, const u8 *command)
{
    StartUnitWarp(scene_context, command[1]);
    return 0x115;
}
