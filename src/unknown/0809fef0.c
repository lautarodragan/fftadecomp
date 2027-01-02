#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0809FEF0.c; SHA256 2bea25b20519bf491ec7d4678e5c28898eb00dba80b880a81d04250e3ccd29fb; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

extern u8 func_0801CC7C(u8 column, u8 row);
extern u8 func_0801CD08(u8 column, u8 row);
extern u8 func_0812EE98(void *unit, u16 entry);
extern s32 func_0812E1A8(void *unit, u8 x, u8 y, u8 other_x, u8 other_y,
                         u16 entry, u8 mode);
extern u8 func_0812EED0(void *unit, u16 entry);

/* Complete [0x0809FEF0, 0x080A0012): 290 bytes, 140 instructions.
 */
u32 func_0809FEF0(void *unit, s8 source_x, s8 source_y, s8 target_x,
                  s8 target_y, u16 entry, u8 alternate)
{
    /* A word-sized local for the u8 result: with a u8 local the tests
       compile to the same instructions but the frame is 32 bytes, not the
       ROM's 28. */
    u32 flags;
    u16 type;
    s8 range;
    u8 eligible;
    s32 dx;
    s32 dy;

    if (!func_0801CC7C(target_x, target_y))
        return 0;
    flags = func_0801CD08(target_x, target_y);
    if (flags & 1)
        return 0;
    if (flags & 8)
        return 0;
    if (source_x == target_x && source_y == target_y)
        return 0;
    type = func_0812EE98(unit, entry);
    if (type != 13 && type != 14 && type != 19) {
        s16 result = func_0812E1A8(unit, source_x, source_y, target_x,
                                   target_y, entry, alternate ? 8 : 1);

        if (result == 0)
            return 0;
        if (result == 1)
            return 1;
    }
    range = func_0812EED0(unit, entry);
    eligible = 0;
    dx = target_x - source_x;
    if (dx < 0)
        dx = -dx;
    dy = target_y - source_y;
    if (dy < 0)
        dy = -dy;
    if (dx + dy <= range)
        eligible = 1;
    return eligible;
}
