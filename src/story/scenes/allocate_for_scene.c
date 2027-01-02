/* 0x08121B64 AllocateForScene */
typedef unsigned int u32;
extern void *gSceneHeap;
extern void *AllocateMemory(void *pool, u32 byte_count);
void *AllocateForScene(u32 byte_count)
{
    return AllocateMemory(gSceneHeap, byte_count);
}
