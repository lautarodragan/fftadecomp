extern void *gCurrentResourceContext;
extern void FreeMemory(void *context, void *resource);

void ReleaseCurrentSceneResource(void *resource)
{
    FreeMemory(gCurrentResourceContext, resource);
}
