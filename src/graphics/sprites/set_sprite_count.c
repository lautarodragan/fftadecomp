/* 0x08001C4C SetSpriteCount */
#include "ffta/unsigned_types.h"

/* Next free OAM slot of each display bank, and the active bank. */
extern u32 gSpriteCounts[2];
extern volatile u8 gSpriteBuffer;

/* Set the active 128-entry OAM bank's next free slot. */
void SetSpriteCount(u32 next_index)
{
    gSpriteCounts[gSpriteBuffer] = next_index;
}
