#ifndef FFTA_ENGINE_HEAP_H
#define FFTA_ENGINE_HEAP_H

#include "ffta/unsigned_types.h"

/* A heap in a buffer of the caller, at most 256 KB. Every block has a header of 12
 * bytes. Places are numbers of 4-byte words from the start of the heap. */
typedef struct Heap {
    u16 first_free;             /* free blocks, smallest first */
    u16 middle_free;            /* searches start here */
    u16 free_count;
    u16 words;
} __attribute__((packed)) Heap;

enum { BLOCK_HEADER_WORDS = 3, BLOCK_FREE = 0x7370, BLOCK_IN_USE = 0x616C };

typedef struct HeapBlock {
    u16 previous;               /* neighbours in memory */
    u16 next;
    u16 state;                  /* BLOCK_FREE or BLOCK_IN_USE: "ps" and "la" in memory */
    u16 words;
    u16 smaller_free;           /* neighbours in the list of free blocks */
    u16 bigger_free;
} __attribute__((packed)) HeapBlock;

Heap *InitializeHeap(void *memory, u32 bytes);
void *AllocateMemory(Heap *heap, u32 bytes);
void FreeMemory(Heap *heap, void *memory);
u32 GetAllocationSize(Heap *heap, const void *memory);
void DisposeHeap(Heap *heap);

#endif
