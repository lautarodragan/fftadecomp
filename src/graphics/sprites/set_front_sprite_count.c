/* 0x08001C1C SetFrontSpriteCount */
#include "ffta/unsigned_types.h"

/* Next free OAM slot of each display bank, and the active bank. */
extern u32 gFrontSpriteCounts[2];
extern volatile u8 gSpriteBuffer;

/* Set the active 48-entry OAM bank's next free slot. */
void SetFrontSpriteCount(u32 next_index)
{
    gFrontSpriteCounts[gSpriteBuffer] = next_index;
}
