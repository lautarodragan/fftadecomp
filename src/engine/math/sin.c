/* 0x08007A4C Sin */

typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

extern const s16 gSineTable[];

s32 Sin(u32 index)
{
    u32 offset = index << 24;
    const s16 *table = gSineTable;

    return *(const s16 *)((offset >> 23) + (u32)table);
}
