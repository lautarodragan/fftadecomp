/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0802DE10.c
 * Original SHA-256: f112da8e0a31495b81fd4522f59705103316629efa62fdde80e588a451de92ce
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0802DE10 FindSentencedUnit */
#include "laws/functions.h"

extern Unit gClanUnits[] __asm__("g_state_02000080");
extern u8 UnitHasYellowCard(Unit *unit) __asm__("func_080C832C");

Unit *FindSentencedUnit(const LawViolation *violation)
{
    Unit *unit = gClanUnits;
    int i;

    for (i = 0; i < 24; i++, unit++) {
        if (unit->violation_id != 0xFF &&
            unit->violation_id == violation->unit_id &&
            UnitHasYellowCard(unit))
            return unit;
    }
    return 0;
}
