/* 0x08123A60 SceneCommandShowPicture */
typedef unsigned char u8;
typedef unsigned int u32;

extern void StartScenePicture(void *scene_context, const u8 *command);

/* Opcode 0x62 queues action 0x108 and returns an alternate code for byte 8. */
u32 SceneCommandShowPicture(void *scene_context, const u8 *command)
{
    StartScenePicture(scene_context, command);
    return command[8] ? 0x115 : 0x110;
}
