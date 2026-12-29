/* Complete [0x0808A098, 0x0808A0B4): 28 bytes including the pool.  Not
 * referenced by a call or pointer in the ROM.  Reads one byte of the
 * four-byte rows at +0x9BA of the scene state. */
typedef unsigned char u8;

typedef struct {
    u8 unknown_000[0x9BA];
    u8 rows[1][4];
} State0808A098;

extern State0808A098 *data_03002818;

u8 func_0808A098(int column, int row)
{
    return data_03002818->rows[row][column];
}
