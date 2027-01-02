/* 0x08121E74 ReleaseSceneHeap */
typedef unsigned char u8;
extern u8 *gSceneHeap;
extern u8 *gSceneHeapMemory;
extern void DisposeHeap(void *);
extern void FreeGlobalPoolBytes(void *);
void ReleaseSceneHeap(void)
{
    DisposeHeap(gSceneHeap);
    FreeGlobalPoolBytes(gSceneHeapMemory);
    gSceneHeap = 0;
    gSceneHeapMemory = 0;
}
