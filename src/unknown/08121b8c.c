#include "engine/tasks/task_tree.h"
struct SceneTaskOwnerView { TaskGroup *group; };
extern struct SceneTaskOwnerView *gSceneOwner;
TaskNode *CreateSceneCommandTask(TaskCallback callback, u16 payload_bytes,
                                const u32 *event_template, TaskNode *parent)
{
    return CreateTaskIn(gSceneOwner->group, callback,
                                  payload_bytes, event_template, parent);
}
