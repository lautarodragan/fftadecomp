/* Complete [0x08029D38, 0x08029D48): 16 bytes.
 * Not catalogued before; no call or pointer reference to it exists in the
 * ROM (unreferenced code). */
typedef unsigned char u8;

typedef struct {
    u8 unknown_00[0x7C];
    void *field_7C;
} Object08029D38;

extern u8 func_08021C5C(void *object);

u8 func_08029D38(Object08029D38 *object)
{
    return func_08021C5C(object->field_7C);
}
