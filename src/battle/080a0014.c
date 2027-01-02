#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080A0014.c; SHA256 8e23f524ae72eba9c95f693e050015b3c3c319c3b1df258ffed71609f2c2a372; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

extern s32 abs(s32 value);

extern int func_0809D79C(s8 x, s8 y);
extern u8 IsBattleGridCellPopulated(u8 column, u8 row) __asm__("func_0801CC7C");
extern u8 ReadBattleGridCellHighByte(u8 column, u8 row) __asm__("func_0801CD08");
extern u8 ReadBattleGridCellPayload(u8 column, u8 row) __asm__("func_0801CC18");
extern u32 GetAbilityProperty(u16 index, u8 selector) __asm__("func_080CCD50");
extern u32 func_0809FEF0(void *unit, s8 source_x, s8 source_y, s8 target_x,
                         s8 target_y, u16 entry, u8 alternate);
extern s32 func_0812E1A8(void *unit, u8 from_x, u8 from_y, u8 to_x, u8 to_y,
                         u16 item, u8 flags);
extern u16 func_080B7C50(void *object, u16 first, u16 second, u8 mode);

/* The absolute height difference between two tiles.  The ROM has this block
 * twice, register for register: 0x080A014E-0x080A0170 here and
 * 0x080A035A-0x080A037C in func_080A0254 (src/080A0254.c), and this macro
 * text reproduces both functions. */
#define HEIGHT_DIFFERENCE(out, from_x, from_y, to_x, to_y)             \
    do {                                                               \
        (out) = ReadBattleGridCellPayload((from_x), (from_y));                     \
        (out) = abs((out) - ReadBattleGridCellPayload((to_x), (to_y)));            \
    } while (0)

/* Complete [0x080A0014, 0x080A0252): 574 bytes, 272 instructions, one
 * literal word (0xFF3F).
 */
s32 CheckBattleActionTileRules(void *context, u8 from_x, u8 from_y,
                               u8 to_x, u8 to_y, u16 action, u16 parameter, u8 flags) __asm__("func_080A0014");
s32 CheckBattleActionTileRules(void *context, u8 from_x, u8 from_y,
                               u8 to_x, u8 to_y, u16 action, u16 parameter, u8 flags)
{
    u8 terrain;
    s32 properties;
    s16 height_limit;
    s16 range;

    if (func_0809D79C(to_x, to_y) <= 0)
        return 0;
    if (func_0809D79C(from_x, from_y) <= 0)
        return 0;
    if (!IsBattleGridCellPopulated(to_x, to_y))
        return 0;
    terrain = ReadBattleGridCellHighByte(to_x, to_y);
    if (terrain & 1)
        return 0;
    if (terrain & 8)
        return 0;

    if (action) {
        if (GetAbilityProperty(action, 4) & 0x80)
            action = 0;
    }
    if (!action)
        return func_0809FEF0(context, from_x, from_y, to_x, to_y,
                             parameter, flags);

    if (!GetAbilityProperty(action, 11) && from_x == to_x && from_y == to_y)
        return 0;
    /* One variable holds both call results: the ROM moves this one into r6
     * (0x080A0110), where the func_080B7C50 value lives (0x080A012A); a
     * separate local stays in r0 and the function compiles to 552 bytes. */
    properties = func_0812E1A8(context, from_x, from_y, to_x, to_y, action, 2);
    if (!properties)
        return 0;
    if (properties == 1)
        return 1;

    properties = func_080B7C50(context, action, parameter, 0);
    height_limit = GetAbilityProperty(action, 5) & 0x7f;
    range = GetAbilityProperty(action, 4) & 0xff3f;
    if (height_limit) {
        s32 height;

        HEIGHT_DIFFERENCE(height, from_x, from_y, to_x, to_y);
        if (height > height_limit)
            return 0;
    }

    switch (properties & 0x70) {
    case 0:
    case 0x10:
    case 0x30:
        {
            s16 dx = abs(from_x - to_x);
            s16 dy = abs(from_y - to_y);
            if (dx && dy)
                return 0;
            if (range)
                return (abs(to_x - from_x) +
                        abs(to_y - from_y))
                    <= range;
        }
        break;
    case 0x20:
        {
            s16 dx = abs(from_x - to_x);
            s16 dy = abs(from_y - to_y);
            s16 distance;

            if (dx >= dy)
                distance = dx;
            else
                distance = dy;
            if (dx == dy || distance > range)
                return 0;
        }
        break;
    case 0x40:
        if (range)
            return (abs(to_x - from_x) +
                    abs(to_y - from_y))
                <= range;
        break;
    }
    return 1;
}
