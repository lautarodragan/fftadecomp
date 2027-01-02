/* 0x08121E48 CreateSceneHeap */
typedef unsigned char u8;
typedef unsigned int u32;
extern void *AllocateGlobalPoolBytes(u32);
extern u8 *InitializeHeap(u8 *, u32);
extern u8 *gSceneHeap;
extern u8 *gSceneHeapMemory;
void CreateSceneHeap(void)
{
    u32 byte_count = 20480;
    u8 *backing;
    u8 *pool;
    backing = AllocateGlobalPoolBytes(byte_count);
    pool = InitializeHeap(backing, byte_count);
    gSceneHeap = pool;
    gSceneHeapMemory = backing;
}
