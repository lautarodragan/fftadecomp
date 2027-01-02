extern void DestroyTask(void *node);

void RemoveSceneTaskBranch(void *node)
{
    DestroyTask(node);
}
