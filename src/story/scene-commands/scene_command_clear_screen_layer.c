/* 0x08123A7C SceneCommandClearScreenLayer */
typedef unsigned char u8;
typedef unsigned int u32;

extern void ClearSceneLayer(void *scene_context, const u8 *command);

/* Opcode 0x63 invokes the observed scene-view reset. */
u32 SceneCommandClearScreenLayer(void *scene_context, const u8 *command)
{
    ClearSceneLayer(scene_context, command);
    return 0x114;
}
