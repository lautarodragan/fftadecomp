#include "engine/tasks/task_tree.h"

extern void *GetTaskData(TaskNode *node);
extern u32 ReadDefinitionObjectDataWord(const void *object);


u32 RemainingBand43_000DABB4(TaskNode *node)
{
    const u32 *payload = (const u32 *)GetTaskData(node);
    return ReadDefinitionObjectDataWord((const void *)payload[1]);
}
