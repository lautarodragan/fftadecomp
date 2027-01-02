/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0802ECEC.c; SHA256 df992b9acfa2d51c56e660952fecb92ff88eb8299e2b151941ef8adf835b2f61; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */
/* 0x0802ECEC MarkLawsRemovedByCard */
#include "laws/functions.h"
#include "laws/law_window.h"

/* Finds the laws that an antilaw card would remove. */
void MarkLawsRemovedByCard(u8 card)
{
    s32 row;

    gLawWindow->marked_rows = 0;
    for (row = 0; row < gLawWindow->law_count; row++) {
        if (gGame.battle.laws[row] != LAW_NONE) {
            if (card > ANTILAW_OF_LAW && card <= ANTILAW_OF_LAW_LAST) {
                if (gGame.battle.laws[row] == card - ANTILAW_OF_LAW)
                    gLawWindow->marked_rows |= 1 << row;
            } else if (card > ANTILAW_OF_GRADE && card <= ANTILAW_OF_GRADE_LAST) {
                if (gLaws[gGame.battle.laws[row]].grade ==
                    card - ANTILAW_OF_GRADE)
                    gLawWindow->marked_rows |= 1 << row;
            } else {
                gLawWindow->marked_rows |= 1 << row;
            }
        }
    }
}
