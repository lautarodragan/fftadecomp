/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08011644.c
 * Original SHA-256: e1b1b70f67beb9755a26a64b4f85fa44b673833319fa4810b4c6b4f4da67dbba
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08011644 StartSpritesOfList */
#include "graphics/sprite_list.h"

void StartSpritesOfList(SpriteIterator *iterator, u8 list)
{
    Sprite **head;

    switch (list) {
    case 0:
        head = &gSpriteList0;
        break;
    case 1:
        head = &gSpriteList1;
        break;
    case 2:
        head = &gDrawnSprites;
        break;
    case 3:
        head = &gSpriteList3;
        break;
    default:
        return;
    }
    iterator->head = head;
    iterator->next = *head;
}
