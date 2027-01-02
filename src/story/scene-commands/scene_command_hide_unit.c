/* 0x08122FFC SceneCommandHideUnit */
typedef unsigned char u8;
typedef unsigned int u32;

extern void ChangeSceneUnitFlags(u32 value, u32 mode, u32 options);

/* Opcode 0x24 forwards its byte operand with the observed (0, 1) mode pair. */
u32 SceneCommandHideUnit(u32 *scene_context,
                                              const u8 *command)
{
    (void)scene_context;
    ChangeSceneUnitFlags(command[1], 0, 1);
    return 0x100;
}
