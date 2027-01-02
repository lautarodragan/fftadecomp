/* 0x0800718C DisposeHeap */
#include "engine/heap.h"

typedef void (*ClearFunction)(void *, u32);
extern ClearFunction const gClearBytes[];

void DisposeHeap(Heap *heap)
{
    gClearBytes[0](heap, 4);
}
