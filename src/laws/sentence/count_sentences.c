/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0802DD58.c
 * Original SHA-256: 1a8216e9729be6e9228dde1a49ce5dfe5a64be1ea2521991446ebf6d96f68a26
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0802DD58 CountSentences */
#include "laws/functions.h"

extern Unit gClanUnits[] __asm__("g_state_02000080");
extern u8 UnitHasYellowCard(Unit *unit) __asm__("func_080C832C");
extern u8 UnitField27HasBit8(Unit *unit) __asm__("func_080C8364");
extern u8 UnitField27HasBit15(Unit *unit) __asm__("func_080C8240");
extern u8 UnitField27HasBit13(Unit *unit) __asm__("func_080C8260");
extern u8 UnitField27HasBit12(Unit *unit) __asm__("func_080C8298");

/* How many violations the sentence screen will show: those of clan units. */
u32 CountSentences(void)
{
    LawViolation *violation = gLawViolations;
    u32 count = 0;
    int i;
    int j;

    for (i = 0; i < VIOLATIONS_MAX; i++, violation++) {
        if (!violation->law)
            return count;
        for (j = 0; j < 24; j++) {
            Unit *unit = &gClanUnits[j];

            if (unit->violation_id != 0xFF && unit->violation_id == violation->unit_id &&
                UnitHasYellowCard(unit) && !UnitField27HasBit8(unit) &&
                !UnitField27HasBit15(unit) && !UnitField27HasBit13(unit) &&
                !UnitField27HasBit12(unit))
                count++;
        }
    }
    return count;
}
