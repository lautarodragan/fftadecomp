/* 0x08013A88 ClearTextTiles */
typedef unsigned short u16;
typedef unsigned int u32;
extern void CpuFastSet(const void *, void *, u32);
void ClearTextTiles(void *destination, u16 count)
{
    u32 zero = 0;
    CpuFastSet(&zero, destination, ((u32)count << 3) | 0x01000000);
}
