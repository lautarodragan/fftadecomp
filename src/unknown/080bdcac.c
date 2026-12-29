/* Complete [0x080BDCAC, 0x080BDCCE): 34 bytes; the following halfword is
 * section alignment.  Not referenced by a call or pointer in the ROM.  Sets
 * one direction bit of the 16x16 byte grid at offset 1024 that
 * CheckBattleCellDirection (0x080BDCD0) tests. */
typedef unsigned char u8;
typedef unsigned int u32;

void func_080BDCAC(void *grid, u8 x, u8 y, u8 direction)
{
    u32 index = x + y * 16;
    u8 *direction_flags = (u8 *)grid + 1024;

    direction_flags[index] |= 1 << direction;
}
