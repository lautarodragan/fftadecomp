/* Complete [0x080BCA14, 0x080BCA22): 14 bytes; the following halfword is
 * section alignment.  Not referenced by a call or pointer in the ROM.  It
 * forwards to func_080BC40C and narrows the result to a byte, next to the
 * func_080BC3B0 forwarder at 0x080BCA08. */
typedef unsigned char u8;

extern u8 func_080BC40C(void *state);

u8 func_080BCA14(void *state)
{
    return func_080BC40C(state);
}
