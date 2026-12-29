/* Complete [0x08085508, 0x08085516): 14 bytes.  Not referenced by a call
 * or pointer in the ROM.  It forwards to func_080876F4 with the entry
 * narrowed to 16 bits. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

extern u32 func_080876F4(u32 index, u16 entry, s32 mode);

void func_08085508(u32 index, u16 entry, s32 mode)
{
    func_080876F4(index, entry, mode);
}
