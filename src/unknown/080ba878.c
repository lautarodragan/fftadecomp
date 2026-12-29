/* Complete [0x080BA878, 0x080BA886): 14 bytes; the following halfword is
 * section alignment.  Not referenced by a call or pointer in the ROM.  It
 * forwards to func_080B7FC8 and narrows the result to a byte. */
typedef unsigned char u8;

extern u8 func_080B7FC8(void *object);

u8 func_080BA878(void *object)
{
    return func_080B7FC8(object);
}
