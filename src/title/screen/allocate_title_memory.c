/* 0x08137AEC AllocateTitleMemory */
extern void *gTitleHeap;
extern void *AllocateMemory(void *pool, unsigned int requested_bytes);

void *AllocateTitleMemory(unsigned int requested_bytes)
{
    return AllocateMemory(gTitleHeap, requested_bytes);
}
