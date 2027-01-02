/* 0x08123968 SceneCommandSetEffectUnit */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SceneEntityRecord SceneEntityRecord;

extern SceneEntityRecord *FindSceneActor(u32 handle);
extern void SetSceneEffectActor(SceneEntityRecord *entity);

/*
 * Selects the entity referenced by this command for later scene operations.
 * The helper stores the resolved pointer in the scene runtime's current-entity
 * slot; the dispatcher return value is 0x110.
 */
u32 SceneCommandSetEffectUnit(u32 *scene_context, const u8 *command)
{
    SceneEntityRecord *entity;

    (void)scene_context;
    entity = FindSceneActor(command[1]);
    SetSceneEffectActor(entity);
    return 0x110;
}
