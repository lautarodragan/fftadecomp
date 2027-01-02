/* 0x08007138 AllocateMemory */
#include "engine/heap.h"

extern HeapBlock *AllocateBlock(Heap *heap, u16 words);

void *AllocateMemory(Heap *heap, u32 bytes)
{
    HeapBlock *block;
    u32 aligned = bytes;

    if (bytes == 0U)
        return (void *)0;
    if ((bytes & 3U) != 0U)
        aligned = (bytes & ~3U) + 4U;
    block = AllocateBlock(heap, (u16)(aligned >> 2));
    return block != 0 ? (u8 *)block + BLOCK_HEADER_WORDS * 4 : (void *)0;
}
