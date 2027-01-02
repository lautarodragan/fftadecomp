/* 0x0801EC78 GetSpritePriorities */
#include "map/map.h"

extern u8 GetSpritePartPriority(s16 x, s16 y, s16 z, s16 offset_x, s16 offset_y,
                                const void *part, u8 flip_x, u8 flip_y);

typedef struct SpriteImage {
    u16 part_count;
    u8 parts[0];            /* 6 bytes each, as in OAM */
} __attribute__((packed)) SpriteImage;

/* x, y, z in world units, the offsets in pixels. priorities gets a byte for each part. */
void GetSpritePriorities(u16 x, u16 y, u16 z, u16 offset_x, u16 offset_y,
                         const SpriteImage *image, u8 *priorities, u8 flip_x, u8 flip_y)
{
    u16 i = 0;

    while ((unsigned)i < (unsigned)image->part_count) {
        priorities[i] = GetSpritePartPriority((s16)x, (s16)y, (s16)z, (s16)offset_x, (s16)offset_y,
                                              image->parts + 6 * i, flip_x, flip_y);
        i++;
    }
}
