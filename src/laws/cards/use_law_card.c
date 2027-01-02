/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 43f7f78cfe893ab4d99d2004e0740459589bfb5c (PR #20)
 * Original file: src/0802F040.c
 * Original SHA-256: b45ff45dd90335263f82551325dd1d2bd03e2c0876f225d627aca79459034a8d
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Validation: data/upstream-imports-20261030.json.
 */
/* 0x0802F040 UseLawCard */
#include "laws/functions.h"
#include "laws/law_window.h"

/* Uses the card chosen in the list. An antilaw card removes the laws that
 * MarkLawsRemovedByCard found; a law card takes the first free slot. */
void UseLawCard(void)
{
    u8 card = gGame.law_cards[gLawWindow->row];
    int i;

    if (card > LAW_LAST) {
        for (i = 0; i < gLawWindow->law_count; i++) {
            if (gGame.battle.laws[i] != LAW_NONE &&
                ((gLawWindow->marked_rows >> i) & 1)) {
                gGame.battle.laws[i] = LAW_NONE;
            }
        }
        CompactActiveLaws();
    } else {
        for (i = 0; i < gGame.battle.law_slots; i++) {
            if (gGame.battle.laws[i] == LAW_NONE) {
                gGame.battle.laws[i] = card;
                break;
            }
        }
    }
    RemoveLawCardAt(gLawWindow->row);
    gGame.battle.law_count = CountActiveLaws();
    CompactLawCards();
    StartLawWindowClosing();
}
