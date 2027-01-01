typedef unsigned char u8;
typedef unsigned int u32;

extern void ProcessSceneActionRecordSelection(u32 command_selector,
                                              u32 command_subtype,
                                              u32 command_flags,
                                              u32 command_argument,
                                              u32 command_mode);

/* Opcode 0x20 unpacks its selector, subtype, flags, argument, and mode. */
u32 ProcessSceneActionRecordFromCommand(u32 *scene_context,
                                        const u8 *command)
{
    ProcessSceneActionRecordSelection(command[1], command[2] & 15,
                                      command[2] >> 4, command[3],
                                      command[4] & 15);
    return 0x110;
}
