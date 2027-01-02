/* 0x08122DD4 SceneCommandShowCaption */
typedef unsigned char u8;
typedef unsigned int u32;

extern void StartSceneCaption(void *scene_context, u32 value);

/* Opcode 0x11 passes command byte 1 to the observed scene helper. */
u32 SceneCommandShowCaption(void *scene_context, const u8 *command)
{
    StartSceneCaption(scene_context, command[1]);
    return 0x115;
}
