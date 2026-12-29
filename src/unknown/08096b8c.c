/* Complete [0x08096B8C, 0x08096B9E): 18 bytes.  Not referenced by a call
 * or pointer in the ROM.  Passes the word at +0x44 to func_0809D458 and
 * returns the first word. */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 field_00;
    u8 unknown_04[0x40];
    u32 field_44;
} Record08096B8C;

extern void func_0809D458(u32 value);

u32 func_08096B8C(Record08096B8C *record)
{
    func_0809D458(record->field_44);
    return record->field_00;
}
