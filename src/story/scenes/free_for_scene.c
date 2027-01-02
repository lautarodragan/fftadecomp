/* 0x08121B78 FreeForScene */
extern void *gSceneHeap;
extern void FreeMemory(void *pool, void *payload);
void FreeForScene(void *payload)
{
    FreeMemory(gSceneHeap, payload);
}
