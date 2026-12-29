/* Complete [0x080BA888, 0x080BA8A2): 26 bytes; the following halfword is
 * section alignment.  Not referenced by a call or pointer in the ROM.  Moves
 * the object drawn by func_080BA8A4 (x/y halfwords at +4/+6) and clears the
 * halfword at +0x18. */
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;

typedef struct {
    void *resource;
    s16 x;
    s16 y;
    u8 unknown_08[0x10];
    u16 unknown_18;
} Object080BA888;

void func_080BA888(Object080BA888 *object, s16 dx, s16 dy)
{
    object->x += dx;
    object->y += dy;
    object->unknown_18 = 0;
}
