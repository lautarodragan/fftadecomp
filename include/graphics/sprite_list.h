#ifndef FFTA_GRAPHICS_SPRITE_LIST_H
#define FFTA_GRAPHICS_SPRITE_LIST_H

#include "graphics/sprite.h"

/* The four heads of gSpritePool by their own addresses. */
extern Sprite *gDrawnSprites;   /* list 2 */
extern Sprite *gSpriteList0;
extern Sprite *gSpriteList1;
extern Sprite *gSpriteList3;
/* The same as an array: lists 2, 0, 1, 3. */
extern Sprite *gSpriteLists[SPRITE_LISTS] __asm__("gDrawnSprites");

/* The original has this code in every function that removes a sprite, in two
 * variants: some load the four addresses, some add to the first. Without do { } while (0),
 * which would change the code. */
#define UNLINK_SPRITE(sprite, list0, list1, list2, list3) \
    { \
        Sprite **head = 0; \
        Sprite *previous; \
        Sprite *next; \
 \
        switch ((sprite)->attributes.list) { \
        case 0: head = &(list0); break; \
        case 1: head = &(list1); break; \
        case 2: head = &(list2); break; \
        case 3: head = &(list3); break; \
        } \
        previous = (sprite)->previous; \
        next = (sprite)->next; \
        if (previous) \
            previous->next = next; \
        else \
            *head = next; \
        if (next) \
            next->previous = previous; \
    }

static inline void FreeSprite(void *pointer)
{
    Sprite *sprite = pointer;

    UNLINK_SPRITE(sprite, gSpriteList0, gSpriteList1, gDrawnSprites, gSpriteList3)
    sprite->state = SPRITE_FREE;
}

static inline void FreeSpriteOfArray(Sprite *sprite)
{
    UNLINK_SPRITE(sprite, gSpriteLists[1], gSpriteLists[2], gSpriteLists[0], gSpriteLists[3])
    sprite->state = SPRITE_FREE;
}

#endif
