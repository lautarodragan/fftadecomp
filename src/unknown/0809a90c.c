#ifndef SINGLE_UNIT_BATTLE_RESET_INTERFACES_H
#define SINGLE_UNIT_BATTLE_RESET_INTERFACES_H
#include "ffta/unsigned_types.h"
struct BattleUnitFieldView;
typedef void (*UnitClearFunction)(void *,u32);
extern UnitClearFunction const gUnitClearFunction;
extern u32 ReadUnitField(const struct BattleUnitFieldView *,u8 selector);

#endif


/* Preserve the two original value queries and the distinct clear ranges;
 * existing unit-field and RAM-clear implementations remain unchanged. */
void ResetSingleUnitBattleFields(struct BattleUnitFieldView *unit)
{
    u8 *unit_phase = (u8 *)unit;
    u32 zero_phase;
    u16 *halfword_cursor;
    u32 value;
    {
        const struct BattleUnitFieldView *first_query_unit = unit;
        /* Both original pointer homes are defined before the first query. */
        value = ReadUnitField(first_query_unit,20);
    }
    zero_phase = 0;
    *(u16 *)(unit_phase + 24) = value;
    value = ReadUnitField((const struct BattleUnitFieldView *)unit_phase,22);
    *(u16 *)(unit_phase + 28) = value;
    halfword_cursor = (u16 *)(unit_phase + 208);
    *halfword_cursor = zero_phase;
    halfword_cursor += 2;
    *halfword_cursor = zero_phase;
    {
        UnitClearFunction const *clear_cell = &gUnitClearFunction;
        halfword_cursor += 10;
        (*clear_cell)(halfword_cursor,8);
        unit_phase += 216;
        (*clear_cell)(unit_phase,16);
    }
}
