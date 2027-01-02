/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801159C.c
 * Original SHA-256: 7069c5071e971aaf4e94c7bc1bc98dcf61910f3e840b9277192393551923a8e4
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801159C InitializeSprites */
#include "graphics/sprite.h"

extern void *AllocateMemory(void *heap, u32 size);
extern void (*const gClearBytes[])(void *destination, u32 size);

void InitializeSprites(void *heap)
{
    SpritePool *pool;

    gSpriteHeap = heap;
    pool = &gSpritePool;
    pool->count = 40;
    pool->slots = AllocateMemory(heap, pool->count * sizeof(Sprite));
    gClearBytes[0](pool->slots, pool->count * sizeof(Sprite));
    pool->list2 = 0;
    pool->list0 = 0;
    pool->list1 = 0;
    pool->list3 = 0;
}
