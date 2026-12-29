/* Complete [0x080B426C, 0x080B4278): 12 bytes including the pool.  Not
 * referenced by a call or pointer in the ROM.  Store counterpart of
 * ReadBattleRecordFallbackSignedValue (0x080B42D4), which sign-extends the
 * same halfword at offset 0x153E. */
typedef unsigned char u8;
typedef signed short s16;

void func_080B426C(void *record, s16 value)
{
    *(s16 *)((u8 *)record + 0x153e) = value;
}
