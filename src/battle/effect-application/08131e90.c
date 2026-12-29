#include "ffta/types.h"

/* Effect context fields used by this callback (same layout as the
 * 08131e90 binding header: unit pointer, per-target amounts, target index). */
typedef struct EffectContext {
    u8 *unit;
    u8 reserved[0x1c];
    s16 amounts[4];
    u8 selected_index;
} EffectContext;

extern u32 ReadUnitField(const u8 *unit, u8 selector);

/* Adds the selected target's amount to unit field 38 and stores the sum,
 * capped at 10, in the unit's halfword at +0xD6. */
void EffectCallback_00131E90(EffectContext *context)
{
    u32 value = ReadUnitField(context->unit, 38);
    s32 amount = (s32)(value + (u32)context->amounts[context->selected_index]);

    if (amount > 10)
        amount = 10;
    *(u16 *)(context->unit + 0xd6) = amount;
}
