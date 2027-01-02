/* 0x081219F4 StartGameOverScene */
/* Method-local interface declarations from the frozen build. */
#ifndef SCENE171_FLOW_INTERFACES_H
#define SCENE171_FLOW_INTERFACES_H
#include "ffta/unsigned_types.h"
typedef struct SceneRootView { u32 fields0[2]; void *task; } SceneRootView;
typedef struct TaskPayloadView { u32 fields0[2]; u32 field8; } TaskPayloadView;
typedef struct FlowSupervisorView { u8 fields0[148]; u16 flags; } FlowSupervisorView;
extern SceneRootView *gStoryScene;
extern FlowSupervisorView gTitleResult;
extern u8 IsStorySceneRunning_Maybe(void);
extern void StartQueuedStoryScene(void);
extern void *StartScene(u32 script_id);
extern TaskPayloadView *GetTaskData(void *task);
extern void QueueStoryScene(u16 content_id);
#endif


void StartGameOverScene(void)
{
    if (IsStorySceneRunning_Maybe()) {
        if (gStoryScene != 0 && gStoryScene->task != 0)
            GetTaskData(gStoryScene->task)->field8 = 0;
        StartScene(171);
    } else {
        QueueStoryScene(171);
        StartQueuedStoryScene();
    }
    gTitleResult.flags |= 1024;
}
