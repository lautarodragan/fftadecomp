/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080115D8.c
 * Original SHA-256: 8df2fd311334dbd9a55c6638c19743b9e582f45d7890db4ba9f9848106bbdf27
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x080115D8 InitializeSpritesWithCount */
#include "graphics/sprite.h"

extern void *AllocateMemory(void *heap, u32 size);
extern void (*const gClearBytes[])(void *destination, u32 size);

void InitializeSpritesWithCount(void *heap, u16 count)
{
    SpritePool *pool;

    gSpriteHeap = heap;
    pool = &gSpritePool;
    pool->count = count;
    pool->slots = AllocateMemory(heap, pool->count * sizeof(Sprite));
    gClearBytes[0](pool->slots, pool->count * sizeof(Sprite));
    pool->list2 = 0;
    pool->list0 = 0;
    pool->list1 = 0;
    pool->list3 = 0;
}
