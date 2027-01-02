#include "engine/tasks/task_tree.h"

extern u32 IsTaskDone(const TaskNode *task);

TaskNode *PollAndReleaseDefinitionChild(TaskNode *task)
{
    if (task != 0) {
        if (IsTaskDone(task) != 0) {
            DestroyTask(task);
            return 0;
        }
    }
    return task;
}
