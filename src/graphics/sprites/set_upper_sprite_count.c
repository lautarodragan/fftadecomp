/* 0x08001C34 SetUpperSpriteCount */
#include "ffta/unsigned_types.h"

/* Next free OAM slot of each display bank, and the active bank. */
extern u32 gUpperSpriteCounts[2];
extern volatile u8 gLateSpriteBuffer;

/* Set the active 32-entry OAM bank's next free slot. */
void SetUpperSpriteCount(u32 next_index)
{
    gUpperSpriteCounts[gLateSpriteBuffer] = next_index;
}
