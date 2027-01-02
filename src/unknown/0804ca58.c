typedef unsigned int u32;

extern unsigned char *data_0201F53C;

extern void *AllocateMemory(void *storage, u32 byte_count);

void *CoreRegion_0004CA58(u32 byte_count)
{
    u32 count_in_r1 = byte_count;
    return AllocateMemory(*(void **)(&data_0201F53C), count_in_r1);
}
