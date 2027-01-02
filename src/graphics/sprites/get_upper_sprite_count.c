/* 0x08001BD4 GetUpperSpriteCount */
typedef unsigned char u8;
typedef unsigned int u32;

/* Next free OAM slot of each display bank, and the active bank. */
extern u32 gUpperSpriteCounts[2];
extern volatile u8 gLateSpriteBuffer;

/* Read the active 32-entry OAM bank's next free slot. */
u32 GetUpperSpriteCount(void)
{
    return gUpperSpriteCounts[gLateSpriteBuffer];
}
