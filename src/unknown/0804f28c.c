#define ADDRESS_083A9CA4 0x083A9CA4

typedef unsigned char u8;typedef unsigned short u16;

struct GlyphSheet {u8 unknown_000[576];u8 digits[10][64];};
extern struct GlyphSheet scratch_object;
extern void DecodeDictionaryEntries(void*,void*,unsigned,unsigned);extern void CpuSet(void*,void*,unsigned);extern unsigned divide(unsigned,unsigned);extern unsigned modulo(unsigned,unsigned);
static inline void CopyDigit(struct GlyphSheet *sheet, u8 digit, u8 *dest)
{
    CpuSet(sheet->digits[digit], dest, 32);
}

void CoreRegion_0004F28C(u8 *p)
{
    unsigned maximum;
    unsigned current;
    u8 tens;
    u8 *dest;
    struct GlyphSheet *scratch = &scratch_object;
    u16 zero;

    if (p[8] == 4 || p[8] == 5) {
        DecodeDictionaryEntries((void *)ADDRESS_083A9CA4, scratch, 0, 0);
        maximum = p[8] == 4 ? 64 : 20;
        dest = (u8 *)0x06012780;
        current = (*(u8 **)p)[4];
        tens = divide(current, 10);
        if (tens) {
            CopyDigit(scratch, tens, dest);
        } else {
            zero = 0;
            CpuSet(&zero, dest, 0x01000020);
        }
        dest += 64;
        CopyDigit(scratch, (u8)modulo(current, 10), dest);
        dest += 64;
        CpuSet((u8 *)scratch + 2016, dest, 16);
        dest += 32;
        CopyDigit(scratch, (u8)divide(maximum, 10), dest);
        dest += 64;
        CopyDigit(scratch, (u8)modulo(maximum, 10), dest);
    }
}
