/* Complete [0x0802D750, 0x0802D764): 20 bytes.
 * Not catalogued before; no call or pointer reference to it exists in the
 * ROM (unreferenced code). */
typedef unsigned char u8;

extern u8 data_020020D0[];

void func_0802D750(void)
{
    data_020020D0[0xB5] ^= 1;
}
