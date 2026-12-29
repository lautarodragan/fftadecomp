/* Complete [0x0808B758, 0x0808B768): 16 bytes including the pool.  Not
 * referenced by a call or pointer in the ROM.  Returns window `index` of
 * the 0x4C-byte window records at 0x030009E0. */
typedef unsigned char u8;

typedef struct {
    u8 unknown_00[0x4C];
} Window0808B758;

extern Window0808B758 data_030009E0[];

Window0808B758 *func_0808B758(int index)
{
    return &data_030009E0[index];
}
