/* 0x08001BBC GetFrontSpriteCount */
typedef unsigned char u8;
typedef unsigned int u32;

/* Next free OAM slot of each display bank, and the active bank. */
extern u32 gFrontSpriteCounts[2];
extern volatile u8 gSpriteBuffer;

/* Read the active 48-entry OAM bank's next free slot. */
u32 GetFrontSpriteCount(void)
{
    return gFrontSpriteCounts[gSpriteBuffer];
}
