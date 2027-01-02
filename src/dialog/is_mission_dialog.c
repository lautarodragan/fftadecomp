/* 0x08018470 IsMissionDialog */
typedef unsigned char u8;
typedef unsigned int u32;
u32 IsMissionDialog(u8 profile);
u32 IsMissionDialog(u8 profile)
{
    u32 result = 0;
    if (profile == 9)
        result = 1;
    return result;
}
