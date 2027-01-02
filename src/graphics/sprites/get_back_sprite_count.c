/* 0x08001C04 GetBackSpriteCount */
#include "ffta/unsigned_types.h"

/* Next free OAM slot of each display bank, and the active bank. */
extern u32 gBackSpriteCounts[2];
extern volatile u8 gLateSpriteBuffer;

/* Read the active 16-entry OAM bank's next free slot. */
u32 GetBackSpriteCount(void)
{
    return gBackSpriteCounts[gLateSpriteBuffer];
}
