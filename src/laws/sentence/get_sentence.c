/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0802FF84.c
 * Original SHA-256: 29c57ddaa8a8b299370ea6ba41141f4aca238f7dfbec2c2a330bb243c724e481
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0802FF84 GetSentence */
#include "laws/functions.h"
#include "ffta/types.h"

extern Unit gClanUnits[] __asm__("g_state_02000080");
extern u32 UnitHasYellowCard(Unit *unit) __asm__("func_080C832C");
extern u32 UnitField27HasBit8(Unit *unit) __asm__("func_080C8364");
extern u32 UnitField27HasBit15(Unit *unit) __asm__("func_080C8240");
extern u32 UnitField27HasBit13(Unit *unit) __asm__("func_080C8260");
extern u32 UnitField27HasBit12(Unit *unit) __asm__("func_080C8298");

/* The violation number `ordinal` of those that CountSentences counts, or 0. */
LawViolation *GetSentence(s32 ordinal)
{
    LawViolation *violation = gLawViolations;
    int count = 0;
    int i;
    int j;

    for (i = 0; i < VIOLATIONS_MAX; i++, violation++) {
        if (!violation->law)
            return 0;
        for (j = 0; j < 24; j++) {
            Unit *unit = &gClanUnits[j];

            if (unit->violation_id != 0xFF && unit->violation_id == violation->unit_id &&
                (u8)UnitHasYellowCard(unit) && !(u8)UnitField27HasBit8(unit) &&
                !(u8)UnitField27HasBit15(unit) && !(u8)UnitField27HasBit13(unit) &&
                !(u8)UnitField27HasBit12(unit)) {
                if (count == ordinal)
                    return violation;
                count++;
            }
        }
    }
    return 0;
}
