/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0802DF10.c
 * Original SHA-256: edfcfa4ee51becf0194146e9a49edb30719562ddfb45516161cb5086c5356701
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0802DF10 CountUnitViolations */
#include "laws/functions.h"

u8 CountUnitViolations(u8 unit_id)
{
    int count = 0;
    LawViolation *entry = gLawViolations;
    int i;

    for (i = 0; i < VIOLATIONS_MAX; i++, entry++) {
        if (entry->law == LAW_NONE)
            return count;
        if (entry->unit_id == unit_id)
            count++;
    }
    return count;
}
