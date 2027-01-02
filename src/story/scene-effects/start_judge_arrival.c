/* 0x0812BD2C StartJudgeArrival */
#ifndef SCENE_ACTION44_H
#define SCENE_ACTION44_H
#include "ffta/unsigned_types.h"
typedef struct TaskNode TaskNode;
typedef void (*TaskCallback)(TaskNode *,u16 *,void *);
struct SceneCommandOwner {u8 unaccessed[6];u8 complete;};
struct SceneAction44Seed {u32 unassigned_phase;struct SceneCommandOwner *owner;u32 unassigned_tail[5];};
typedef char SeedSize[sizeof(struct SceneAction44Seed)==28?1:-1];
extern void UpdateJudgeArrival(TaskNode *,u16 *,void *);
extern TaskNode *AddSceneTask(TaskCallback,u16,const u32 *,TaskNode *);
#endif

void StartJudgeArrival(struct SceneCommandOwner *owner);
void StartJudgeArrival(struct SceneCommandOwner *owner)
{
    struct SceneAction44Seed seed;
    owner->complete=0;
    seed.owner=owner;
    AddSceneTask(UpdateJudgeArrival,68,(const u32 *)&seed,0);
}
