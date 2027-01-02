/* 0x08007170 FreeMemory */
#include "engine/heap.h"

extern void ReleaseBlock(Heap *heap, HeapBlock *block);

/* There is no check: 0 destroys the heap. */
void FreeMemory(Heap *heap, void *memory)
{
    ReleaseBlock(heap, (HeapBlock *)((u32)memory - BLOCK_HEADER_WORDS * 4));
}
