/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08011614.c
 * Original SHA-256: 56da4d007515a727f36319e51a76ac8e727e964873429a1cbc600cdcc260faad
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08011614 ReleaseSprites */
#include "graphics/sprite.h"

extern void FreeMemory(void *heap, void *block);

void ReleaseSprites(void)
{
    void *heap = gSpriteHeap;
    SpritePool *pool = &gSpritePool;

    FreeMemory(heap, pool->slots);
    pool->slots = 0;
}
