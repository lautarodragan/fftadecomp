/* Complete [0x08057CC0, 0x08057CDC): 28 bytes.
 * Not catalogued before; no call or pointer reference to it exists in the
 * ROM (unreferenced code). */
typedef unsigned char u8;

u8 func_08057CC0(u8 *object)
{
    return object[0x103] + object[0x102] * 2;
}
