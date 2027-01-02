#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080BD7D4.c; SHA256 a4c9a0e552fde4edaee1b9034aeebd15ee7f31995a92aa8cd66ec9d214f806ef; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* func_080BD7D4 - complete [0x080BD7D4, 0x080BD8CA): 246 bytes, 121 instructions.
 *
 * Walks the diamond rings of radius 1, 2, ... around the unit's position and
 * stores the first cell that func_08099F58 accepts and for which
 * func_080BD35C, called with the unit's position temporarily set to that
 * cell, returns zero.  The ring walk is the one in func_080B44F8 and
 * func_080C127C.
 */
typedef struct {
    u8 unknown_00[0xF6];
    u8 x;
    u8 y;
} Unit;

typedef struct {
    Unit *unit;
    u8 unknown_04[0x7C];
    void *world;
} Context;

extern s32 func_08099F58(Context *context, s8 x, s8 y, u8 range);
extern u8 func_080BD35C(void *world, s8 x, s8 y, s8 length);

void func_080BD7D4(Context *context, u8 *output_x, u8 *output_y, s8 length)
{
    s32 radius;
    u8 original_x = context->unit->x;
    u8 original_y = context->unit->y;
    s32 x;
    s32 y;
    s32 step_x;
    s32 step_y;

    for (radius = 1; ; radius++) {
        x = original_x - radius;
        y = original_y;
        step_x = 1;
        step_y = -1;

        while (1) {
            if (func_08099F58(context, x, y, 0xFF)) {
                u8 blocked;

                context->unit->x = x;
                context->unit->y = y;
                blocked = func_080BD35C(context->world, x, y, length);
                context->unit->x = original_x;
                context->unit->y = original_y;
                if (!blocked) {
                    *output_x = x;
                    *output_y = y;
                    return;
                }
            }

            if (original_x == x && original_y == y)
                break;
            x += step_x;
            y += step_y;
            if (x == original_x) {
                step_y = -step_y;
                if (step_x == 1 && step_y == -1)
                    break;
            }
            if (y == original_y) {
                step_x = -step_x;
                if (step_x == 1 && step_y == -1)
                    break;
            }
        }
    }
}
