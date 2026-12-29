/* Complete [0x0804C7B4, 0x0804C7C8): 20 bytes.
 * Not catalogued before; no call or pointer reference to it exists in the
 * ROM (unreferenced code). */
typedef unsigned char u8;
typedef unsigned short u16;

/* 28-byte display records, the same layout as 0804C788 and 0804C044 use;
 * field +0x0A is their per-record counter. */
typedef struct {
    u8 unknown_00[0x0A];
    u16 counter;
    u8 unknown_0c[0x10];
} DisplayRecord0804C7B4;

void func_0804C7B4(DisplayRecord0804C7B4 *records, u16 index, u8 value)
{
    records[index].counter = value;
}
