/* 0x08121B8C AddSceneTask */
#include "engine/tasks/task_tree.h"
struct SceneTaskOwnerView { TaskGroup *group; };
extern struct SceneTaskOwnerView *gStoryScene;
TaskNode *AddSceneTask(TaskCallback callback, u16 payload_bytes,
                                const u32 *event_template, TaskNode *parent)
{
    return CreateTaskIn(gStoryScene->group, callback,
                                  payload_bytes, event_template, parent);
}
