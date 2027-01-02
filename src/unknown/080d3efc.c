#include "engine/tasks/task_tree.h"
extern void DestroyTask(TaskNode *node);
void ReleaseOwnedEffectTask(TaskNode *node) __asm__("CoreDependency29_000D3EFC");
void ReleaseOwnedEffectTask(TaskNode *node)
{
    DestroyTask(node);
}
