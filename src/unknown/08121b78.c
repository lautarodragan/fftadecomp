extern void *gSceneTaskPool;
extern void FreeMemory(void *pool, void *payload);
void ReleaseSceneTaskAllocation(void *payload)
{
    FreeMemory(gSceneTaskPool, payload);
}
