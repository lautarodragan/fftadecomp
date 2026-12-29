#include "ffta/types.h"

/* The 8-byte placement record this scene command builds and passes by value
 * (two words) to func_08127C10 / func_08127BC4.  The first word's low byte
 * is written as a 32-bit bitfield; func_08124E74 fills the halfwords at +2
 * and +4 from the entity and the two signed offsets. */
typedef struct {
    u32 entity : 8;
    u32 direction : 8;
    u32 x : 16;
    s16 y;
    u16 value;
} ScenePlacement;

extern void func_08124E74(u8 entity, s8 dx, s8 dy, void *x, s16 *y);
extern void func_08127C10(void *context, ScenePlacement placement);
extern void func_08127BC4(void *context, ScenePlacement placement);

/* Scene command: operands entity, dx, dy, direction, mode, value (u16, two
 * bytes); mode 1 selects func_08127C10, any other func_08127BC4. */
u32 func_08123408(void *context, const u8 *command)
{
    ScenePlacement placement;

    placement.entity = command[1];
    func_08124E74(placement.entity, command[2], command[3], (u8 *)&placement + 2, &placement.y);
    ((u8 *)&placement)[1] = command[4];
    placement.value = command[6] | (command[7] << 8);
    if (command[5] == 1)
        func_08127C10(context, placement);
    else
        func_08127BC4(context, placement);
    return 0x115;
}
