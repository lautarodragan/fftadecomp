typedef unsigned char u8;
extern u8 *gSceneTaskPool;
extern u8 *gSceneTaskPoolBacking;
extern void DisposeHeap(void *);
extern void FreeGlobalPoolBytes(void *);
void ReleaseSceneTaskPool(void)
{
    DisposeHeap(gSceneTaskPool);
    FreeGlobalPoolBytes(gSceneTaskPoolBacking);
    gSceneTaskPool = 0;
    gSceneTaskPoolBacking = 0;
}
