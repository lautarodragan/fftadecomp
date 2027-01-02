/* 0x08137B00 FreeTitleMemory */
extern void *gTitleHeap;
extern void FreeMemory(void *pool, void *allocation);

void FreeTitleMemory(void *allocation)
{
    FreeMemory(gTitleHeap, allocation);
}
