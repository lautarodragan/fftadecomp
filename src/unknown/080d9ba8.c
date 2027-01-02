#include "engine/tasks/task_tree.h"

typedef signed short s16;

extern void *GetTaskData(TaskNode *);
extern void SetDefinitionObjectFlagFour(void *,u8);
void SetDefinitionTaskFlagFour(TaskNode *task,u8 enabled)
{
    void *payload = GetTaskData(task);
    SetDefinitionObjectFlagFour(((void **)payload)[1],enabled);
}
