/* 0x08007A60 Cos */

typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

extern const s16 gSineTable[];

s32 Cos(u32 index)
{
    u32 offset = index << 24;
    const s16 *table = gSineTable;

    offset >>= 23;
    offset += 0x80;
    return *(const s16 *)(offset + (u32)table);
}
