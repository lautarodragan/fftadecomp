/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08011634.c
 * Original SHA-256: a801da02c56221c4cbdd8bbc4bc6ec482e6c31e8a2a281339b221b411e379e00
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08011634 StartDrawnSprites */
#include "graphics/sprite_list.h"

void StartDrawnSprites(SpriteIterator *iterator)
{
    iterator->head = &gDrawnSprites;
    iterator->next = gDrawnSprites;
}
