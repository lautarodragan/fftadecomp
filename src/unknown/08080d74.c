/* Complete [0x08080D74, 0x08080DB4): 60 bytes and two bytes of pool
 * alignment.  Not referenced by a call or pointer in the ROM.  It writes
 * tile 0 or 0xD154 at cell (28, 5) of layer 2's plane 1 depending on
 * func_080C832C(unit), and returns whether it was nonzero. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

extern u8 func_080C832C(void *unit);
extern u16 *func_0808B8E4(u32 index, u32 plane, s32 x, s32 y);

u32 func_08080D74(void *unit)
{
    u8 result = func_080C832C(unit);

    if (result != 0) {
        *func_0808B8E4(2, 1, 28, 5) = 0xD154;
        return 1;
    } else {
        *func_0808B8E4(2, 1, 28, 5) = result;
        return 0;
    }
}
