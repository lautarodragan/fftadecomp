/* Complete [0x08089D78, 0x08089D84): 12 bytes including the pool.  Not
 * referenced by a call or pointer in the ROM.  Reads the byte at +0x105. */
typedef unsigned char u8;

typedef struct {
    u8 unknown_000[0x105];
    u8 field_105;
} Record08089D78;

u8 func_08089D78(Record08089D78 *record)
{
    return record->field_105;
}
