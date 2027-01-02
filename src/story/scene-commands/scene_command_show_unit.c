/* 0x08122FE8 SceneCommandShowUnit */
typedef unsigned char u8;
typedef unsigned int u32;

extern void ChangeSceneUnitFlags(u32 value, u32 mode, u32 options);

/* Opcode 0x23 forwards its byte operand with the observed (1, 0) mode pair. */
u32 SceneCommandShowUnit(u32 *scene_context, const u8 *command)
{
    (void)scene_context;
    ChangeSceneUnitFlags(command[1], 1, 0);
    return 0x100;
}
