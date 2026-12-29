/* Complete [0x080BC9F0, 0x080BC9FC): 12 bytes.  Not referenced by a call or
 * pointer in the ROM.  Allocates 80 bytes through func_08022840. */
typedef unsigned int u32;

extern void *func_08022840(u32 size);

void *func_080BC9F0(void)
{
    return func_08022840(80);
}
