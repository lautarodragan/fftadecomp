#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/081302F8.c; SHA256 5672909a09b6785b7919af15fbe04f5e5ab7d103a72153d893458f58a5bcafe9; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x081302F8, 0x0813034A): 82 bytes, 38 instructions.
 *
 * Unless the unit's byte at 0xFD is 5, returns func_0813034C(unit, height of
 * (x, y) - height of (other_x, other_y)), heights from GetCellHeight.
 */
typedef struct {
    u8 unknown_00[0xFD];
    u8 movement;
} Unit;

extern u8 GetCellHeight(u8 column, u8 row);
extern s16 func_0813034C(void *unit, s16 limit);

/* The coordinates are s8: the only caller, func_080A23B8, sign-extends all
 * four arguments before both calls (0x080A2A14..0x080A2A2A and 0x080A3502..
 * 0x080A351E), as agbcc does for s8 parameters.  Used only as u8, they are
 * narrowed with lsrs at entry here. */
s16 func_081302F8(Unit *unit, s8 x, s8 y, s8 other_x, s8 other_y)
{
    u8 height;

    if (unit->movement == 5)
        return 0;
    height = GetCellHeight(x, y);
    return func_0813034C(unit, height - GetCellHeight(other_x, other_y));
}
