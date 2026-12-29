/* Complete [0x08021DDC, 0x08021DE0): 4 bytes.
 * Not catalogued before; no call or pointer reference to it exists in the
 * ROM (unreferenced code). */
typedef struct {
    void *unknown_00;
    void *field_04;
} Object08021DDC;

void *func_08021DDC(Object08021DDC *object)
{
    return object->field_04;
}
