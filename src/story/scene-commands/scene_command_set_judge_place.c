/* 0x081239DC SceneCommandSetJudgePlace */
typedef unsigned char u8;
typedef unsigned int u32;

extern u8 gTextContext[];

/* Opcode 0x5d stores two command bytes in the content state. */
u32 SceneCommandSetJudgePlace(void *scene_context, const u8 *command)
{
    (void)scene_context;
    gTextContext[0xa6] = command[1];
    gTextContext[0xa7] = command[2];
    return 0x110;
}
