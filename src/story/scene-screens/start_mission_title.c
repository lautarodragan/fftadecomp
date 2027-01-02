/* 0x081286DC StartMissionTitle */
#include "ffta/unsigned_types.h"
struct MissionNoticeEvent {
    u32 unused_00;
    u8 *owner;
    u32 unused_08[3];
    u16 mode;
    u8 unused_16[6];
};
typedef u32 (*MissionNoticeCallback)(u32,void *,void *);
extern u32 UpdateMissionTitle(u32,void *,void *);
extern void *AddSceneTask(MissionNoticeCallback,u32,const struct MissionNoticeEvent *,u32);

void StartMissionTitle(u8 *owner,u32 incoming_mode);
void StartMissionTitle(u8 *owner,u32 incoming_mode)
{
    struct MissionNoticeEvent event;
    u32 mode = (u8)incoming_mode;
    owner[6] = 0;
    event.owner = owner;
    event.mode = (u16)mode;
    AddSceneTask(UpdateMissionTitle,1040,&event,0);
}
