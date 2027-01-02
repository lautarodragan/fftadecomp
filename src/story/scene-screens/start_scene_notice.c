/* 0x081263DC StartSceneNotice */
#include "ffta/unsigned_types.h"
struct SceneDialogEvent {
    u32 unknown_00;
    void *scene;
    u8 unknown_08[12];
    u16 mode;
    u16 message;
    u8 unknown_24[4];
};
typedef char EventSizeCheck[(sizeof(struct SceneDialogEvent)==28)?1:-1];
extern u32 AddSceneTask(void (*callback)(void),u32 bytes,void *event,void *parent);
extern void UpdateSceneNotice(void);
void StartSceneNotice(u8 *scene,u32 raw_mode,u32 raw_message);
void StartSceneNotice(u8 *scene,u32 raw_mode,u32 raw_message)
{
    struct SceneDialogEvent event;
    u32 mode=(u8)raw_mode;
    u32 message=(u8)raw_message;
    scene[6]=0;
    event.scene=scene;
    event.mode=mode;
    event.message=message;
    AddSceneTask(UpdateSceneNotice,180,&event,*(void **)(scene+8));
}
