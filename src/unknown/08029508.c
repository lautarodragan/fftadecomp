/* Complete [0x08029508, 0x08029514): 12 bytes.
 * Not catalogued before; no call or pointer reference to it exists in the
 * ROM (unreferenced code). */
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 unknown_00[0x0C];
    u16 field_0C;
} State08029508;

extern State08029508 *data_0200F438;

void func_08029508(u16 value)
{
    data_0200F438->field_0C = value;
}
