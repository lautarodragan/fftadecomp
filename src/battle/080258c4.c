#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080258C4.c; SHA256 f4bdfd41fc8bb83e37a6ccc6f2b7c9a8b11827696863b1a9ddf8ea58ec50d966; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

/* Complete [0x080258C4, 0x080258F8): 52 bytes, 25 instructions.
 *
 * Scales `value` by the code func_080CD50C returns for the unit: 10 halves
 * it rounding up, 4 doubles it, anything else returns it unchanged.  The
 * arithmetic is 16-bit throughout.
 */
enum SlotBScaleCode {
    SLOT_B_HALVE_ROUND_UP_CODE = 10,
    SLOT_B_DOUBLE_CODE = 4
};

extern u8 ReadAbilitySlotBValue(const void *unit) __asm__("func_080CD50C");

u16 ScaleValueByAbilitySlotB(const void *unit, u16 value) __asm__("func_080258C4");
u16 ScaleValueByAbilitySlotB(const void *unit, u16 value)
{
    u8 slot_b_value = ReadAbilitySlotBValue(unit);
    u16 result = value;

    if (slot_b_value == SLOT_B_HALVE_ROUND_UP_CODE) {
        if (result & 1)
            result++;
        result >>= 1;
    } else if (slot_b_value == SLOT_B_DOUBLE_CODE) {
        result *= 2;
    }
    return result;
}
