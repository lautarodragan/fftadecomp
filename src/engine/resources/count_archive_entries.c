/* 0x080071E4 CountArchiveEntries */
typedef unsigned char u8;
typedef unsigned short u16;

u16 CountArchiveEntries(const u8 *archive)
{
    return *(const u16 *)(archive + 2);
}
