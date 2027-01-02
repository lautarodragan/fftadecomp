/* 0x08001C64 SetBackSpriteCount */
#include "ffta/unsigned_types.h"

/* Next free OAM slot of each display bank, and the active bank. */
extern u32 gBackSpriteCounts[2];
extern volatile u8 gLateSpriteBuffer;

/* Set the active 16-entry OAM bank's next free slot. */
void SetBackSpriteCount(u32 next_index)
{
    gBackSpriteCounts[gLateSpriteBuffer] = next_index;
}
