#ifndef FFTA_GRAPHICS_SPRITE_H
#define FFTA_GRAPHICS_SPRITE_H

#include "ffta/types.h"

/* Animated pictures that are drawn with hardware sprites: effects of abilities,
 * objects of scenes. CreateAnimatedSprite takes a slot, UpdateSprites advances all
 * of them every frame, and DrawSprites (func_080D3024) draws list 2. */

enum SpriteState {
    SPRITE_FREE = 0,
    SPRITE_PLAYING = 1,
    SPRITE_FINISHED = 2,
};

/* What a position means. Only SPRITE_SPACE_WORLD sprites are sorted by depth. */
enum SpriteSpace {
    SPRITE_SPACE_SCREEN = 0,
    SPRITE_SPACE_MAP = 1,       /* pixels of the map, scrolls with the camera */
    SPRITE_SPACE_WORLD = 2,     /* 32 units for a cell, see map/map.h */
};

enum SpriteFlag {
    SPRITE_HIDDEN = 0x0001,
    SPRITE_SINGLE_IMAGE = 0x0002,
    SPRITE_SINGLE_FRAME = 0x0004,
    SPRITE_FLICKER = 0x0008,            /* every other frame */
    SPRITE_BLINK = 0x0010,              /* blink_on frames on, blink_off frames off */
    SPRITE_BLINKED_OFF = 0x0020,        /* the dark phase of both */
    SPRITE_BACKWARDS = 0x0040,
    SPRITE_FIXED_ORDER = 0x0080,        /* not sorted by depth */
    SPRITE_HIDE_AT_END = 0x0100,
    SPRITE_REMOVE_AT_END = 0x0200,
    SPRITE_STOP_AT_END = 0x0400,
    SPRITE_REPEAT = 0x0800,             /* repeats times */
    SPRITE_PAUSED = 0x1000,
    SPRITE_SHORT_FRAME_OFFSETS = 0x2000,
    SPRITE_SHORT_ANIMATIONS = 0x4000,
};

typedef struct SpriteAttributes {
    const void *image;      /* 0x18 */
    u8 list;                /* 0x1C: 0 to 3 */
    u8 space;               /* 0x1D: enum SpriteSpace */
    s16 x;
    s16 y;                  /* height, up */
    s16 z;
    u8 affine;              /* 0x24 */
    u8 object_mode;         /* 1: blended, 2: window */
    u8 mosaic;
    u8 color_mode;
    u8 flip_x;              /* 0x28 */
    u8 flip_y;
    u8 oam_priority;
    u8 palette;
    s16 tile;               /* 0x2C */
    s16 depth;
    s8 order;               /* 0x30: smaller is in front */
    u8 double_size;
    s16 scale_x;
    s16 scale_y;
    s16 angle;
} SpriteAttributes;

typedef struct Sprite {
    u8 state;               /* 0x00: enum SpriteState */
    u8 blink_on;
    u8 blink_off;
    u8 blink_elapsed;
    const u8 *frames;       /* 0x04: offsets, then the images */
    const u8 *animations;   /* 0x08: offsets, then the steps */
    u16 animation;          /* 0x0C */
    s16 step;
    s16 elapsed;
    u16 step_count;
    u16 flags;              /* 0x14: enum SpriteFlag */
    s16 repeats;            /* -1: for ever */
    SpriteAttributes attributes;
    struct Sprite *previous; /* 0x38 */
    struct Sprite *next;
} Sprite;

/* An animation: a number of steps, and for each step the frame and how long it is
 * shown. 999 in the last step of the long form means: from the beginning again. */
typedef struct __attribute__((packed)) SpriteAnimation {
    u16 step_count;
    struct __attribute__((packed)) {
        u16 frame;
        u16 duration;
    } steps[0];
} SpriteAnimation;

/* With SPRITE_SHORT_ANIMATIONS. */
typedef struct __attribute__((packed)) ShortSpriteAnimation {
    u16 step_count;
    struct __attribute__((packed)) {
        u8 frame;
        u8 duration;
    } steps[0];
} ShortSpriteAnimation;

#define SPRITE_STEP_RESTART 999

#define SPRITE_LISTS 4

typedef struct SpritePool {
    u16 count;
    Sprite *list2;          /* 0x04: the list that is drawn */
    Sprite *list0;
    Sprite *list1;
    Sprite *list3;
    Sprite *slots;
} SpritePool;

typedef struct SpriteIterator {
    Sprite **head;
    Sprite *next;
} SpriteIterator;

typedef char SpriteSizeCheck[sizeof(Sprite) == 0x40 ? 1 : -1];
typedef char SpriteAttributesCheck[sizeof(SpriteAttributes) == 0x20 ? 1 : -1];

extern SpritePool gSpritePool;
extern void *gSpriteHeap;

extern void InitializeSprites(void *heap);
extern void InitializeSpritesWithCount(void *heap, u16 count);
extern void ReleaseSprites(void);
extern void UpdateSprites(void);

extern Sprite *CreateAnimatedSprite(const void *frames, const void *animations, u16 animation,
                                    u8 space, s16 x, s16 y, s16 z, s16 tile, s16 palette,
                                    u16 flags);
extern Sprite *CreateSpriteInList(u8 list, const void *frames, const void *animations,
                                  u16 animation, u8 space, s16 x, s16 y, s16 z, s16 tile,
                                  s16 palette, u16 flags);
extern void RemoveSprite(Sprite *sprite);
extern Sprite *RemoveSpriteIfFinished(Sprite *sprite);
extern void RemoveSprites(Sprite **sprites, u16 count);
extern s16 RemoveFinishedSprites(Sprite **sprites, u16 count);
extern void RemoveSpritesOfList(u8 list);
extern void RemoveAllSprites(void);
extern u32 IsSpriteFinished(const Sprite *sprite);

extern void SetSpriteAnimation(Sprite *sprite, u16 animation);
extern void SetSpriteStep(Sprite *sprite, u16 step);
extern void RestartSprite(Sprite *sprite);
extern void SetSpriteRepeatCount(Sprite *sprite, s16 count);
extern void SetSpriteStopAtEnd(Sprite *sprite, u8 enabled);
extern void RemoveSpriteWhenFinished(Sprite *sprite);
extern void HideSpriteWhenFinished(Sprite *sprite);
extern void SetSpriteBackwards(Sprite *sprite, u8 enabled);
extern void SetSpritePaused(Sprite *sprite, u8 enabled);
extern void SetSpriteVisible(Sprite *sprite, u8 visible);
extern void SetSpriteFlicker(Sprite *sprite, u8 enabled);
extern void SetSpriteBlink(Sprite *sprite, u8 enabled, u8 frames_on, u8 frames_off);
extern void SetSpriteImage(Sprite *sprite, const void *image);

extern void SetSpriteOrder(Sprite *sprite, s16 order);
extern void SetSpriteScale(Sprite *sprite, s16 scale_x, s16 scale_y, s16 angle);

#endif
