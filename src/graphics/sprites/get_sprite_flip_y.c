/* 0x08011130 GetSpriteFlipY */
typedef unsigned char u8;
typedef unsigned int u32;
u32 GetSpriteFlipY(const u8*);
u32 GetSpriteFlipY(const u8 *object)
{
    return object[41];
}
