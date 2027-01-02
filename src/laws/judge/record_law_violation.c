/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0802DC60.c; SHA256 4712f99e7e0b5849af113fa3e6b6b9a73f5f38633c5823550f083c559a22d0d5; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */
/* 0x0802DC60 RecordLawViolation */
#include "laws/functions.h"

extern Unit *FindViolator(const LawViolation *violation);

/* Notes a card for the sentence after the battle. A unit gets at most two. */
void RecordLawViolation(u8 unit_id, u8 law, u8 red_card)
{
    LawViolation *record = NewLawViolation();
    LawViolation *entry;
    Unit *unit;
    int count;
    int i;

    if (record == 0 || unit_id == 0xFF)
        return;

    entry = gLawViolations;
    count = 0;
    for (i = 0; i < VIOLATIONS_MAX; i++, entry++) {
        if (entry->law != LAW_NONE && entry->unit_id == unit_id)
            count++;
    }
    if (count > 1)
        return;

    record->unit_id = unit_id;
    record->law = law;
    record->red_card = red_card != 0;
    record->sentence = (gLaws + law)->sentence;
    unit = FindViolator(record);
    if (unit == 0) {
        record->severity = 0;
        record->unused_13 = 0;
        record->unused_03 = 0;
    } else {
        record->severity = GetSentenceSeverity(unit);
        record->unused_13 = 0;
        record->unused_03 = 0;
    }
}
