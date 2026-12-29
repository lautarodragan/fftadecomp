/* Complete [0x080748BC, 0x08074908): 76 bytes including both pools.  Not
 * referenced by a call or pointer in the ROM.  It copies one of the two
 * 30-tile rows that func_0807411C selects with flag_5 into window 4's
 * second plane. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 unknown_00[0x1C];
    u16 *second_plane;
    u8 unknown_20[0x2C];
} Window080748BC;

extern Window080748BC data_030009E0[];
extern const u16 data_0894FF88[];
extern const u16 data_0894FFC4[];
extern void func_08035578(const u16 *source, u16 *destination, u32 count, u16 offset);

void func_080748BC(u32 alternate)
{
    if (alternate)
        func_08035578(data_0894FF88, data_030009E0[4].second_plane, 30, 0x15B);
    else
        func_08035578(data_0894FFC4, data_030009E0[4].second_plane, 30, 0x15B);
}
