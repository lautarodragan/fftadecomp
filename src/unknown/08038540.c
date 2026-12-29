/* Complete [0x08038540, 0x08038564): 36 bytes.
 * Not catalogued before; no call or pointer reference to it exists in the
 * ROM (unreferenced code). */
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 field_00;
    u8 unknown_01;
    u16 field_02;
} Entry08038540;

typedef struct {
    u8 unknown_0000[0x2B08];
    Entry08038540 entries[1];
} State08038540;

extern State08038540 g_state_02000000;

void func_08038540(u16 index)
{
    g_state_02000000.entries[index].field_00 = 0;
    g_state_02000000.entries[index].field_02 = 0;
}
