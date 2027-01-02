#define ADDRESS_0200F434 0x0200f434

typedef unsigned int u32;
extern void *AllocateMemory(void *pool, u32 byte_count);
void *AllocateGlobalPoolBytes(u32 byte_count)
{
    return AllocateMemory(*(void **)ADDRESS_0200F434, byte_count);
}
