/* Complete [0x08021AC4, 0x08021ACE): 10 bytes; 2 zero alignment bytes follow.
 * Not catalogued before; no call or pointer reference to it exists in the
 * ROM (unreferenced code). */
typedef unsigned char u8;
typedef unsigned short u16;

void func_08021AC4(u8 *object, u16 value)
{
    *(u16 *)(object + 0x1E0) = value;
}
