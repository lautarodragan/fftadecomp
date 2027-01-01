typedef unsigned char u8;
typedef unsigned int u32;

extern void ApplySceneCommandOperands(u32 *scene_context,
                                      u32 command_selector,
                                      u32 command_subtype,
                                      u32 action_kind,
                                      u32 selector_flags,
                                      u32 command_value);

/* Opcode 0x41 splits command byte 2 into low subtype and high flags. */
u32 ApplySceneCommandFromPackedOperands(u32 *scene_context,
                                        const u8 *command)
{
    ApplySceneCommandOperands(scene_context, command[1], command[2] & 0x0f,
                              1, (command[2] & 0x70) >> 4, command[3]);
    return 0x115;
}
