typedef unsigned int u32;
extern void *gSceneTaskPool;
extern void *AllocateMemory(void *pool, u32 byte_count);
void *AllocateSceneTaskBytes(u32 byte_count)
{
    return AllocateMemory(gSceneTaskPool, byte_count);
}
