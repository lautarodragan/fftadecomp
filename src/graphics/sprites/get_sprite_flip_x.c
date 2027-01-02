/* 0x08011128 GetSpriteFlipX */
typedef unsigned char u8;
typedef unsigned int u32;
u32 GetSpriteFlipX(const u8*);
u32 GetSpriteFlipX(const u8 *object)
{
    return object[40];
}
