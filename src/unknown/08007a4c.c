
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

extern const s16 data_08149568[];

s32 CoreFrontier_00007A4C(u32 index)
{
    u32 offset = index << 24;
    const s16 *table = data_08149568;

    return *(const s16 *)((offset >> 23) + (u32)table);
}
