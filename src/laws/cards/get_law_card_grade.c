/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080CCA20.c; SHA256 adf35db48d547605cae23e25c11c7f2a797e52658df920fb1dc1a5e0b4c8ae19; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */
/* 0x080CCA20 GetLawCardGrade */
#include "laws/functions.h"

u8 GetLawCardGrade(u16 card)
{
    if (card > ANTILAW_OF_LAW_LAST)
        return gGradeCards[card - ANTILAW_OF_LAW_LAST - 1].grade;
    return gLaws[card > LAW_LAST ? card - ANTILAW_OF_LAW : card].grade;
}
