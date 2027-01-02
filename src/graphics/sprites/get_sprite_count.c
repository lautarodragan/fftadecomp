/* 0x08001BEC GetSpriteCount */
typedef unsigned char u8;
typedef unsigned int u32;

/* Next free OAM slot of each display bank, and the active bank. */
extern u32 gSpriteCounts[2];
extern volatile u8 gSpriteBuffer;

/* Read the active 128-entry OAM bank's next free slot. */
u32 GetSpriteCount(void)
{
    return gSpriteCounts[gSpriteBuffer];
}
