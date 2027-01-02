/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080CC598.c
 * Original SHA-256: 011f24fcfbeb713070d2041ba4d7a65f111d22614cd73004fbd35e4e480f3ecf
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x080CC598 GetPardonTerms */
#include "laws/functions.h"

/* Limits of gGame.unknown_1f68[0] and of the unit's level; each list ends with 0. */
extern const u8 gPardonPriceSteps[] __asm__("data_08394792");
extern const u8 gPardonTimeSteps[] __asm__("data_0839478C");

/* What it takes to clear the record of a unit: gil, and battles in prison. */
void GetPardonTerms(const Unit *unit, u32 *price_out, u8 *battles_out)
{
    u8 i;
    u8 j;
    u8 factor;
    u32 price;

    i = 0;
    factor = 1;
    while (gGame.unknown_1f68[0] > gPardonPriceSteps[i]
           && gPardonPriceSteps[i] != 0) {
        i++;
        factor++;
    }
    price = (unit->yellow_cards + unit->red_cards * 2) * factor * 1000;
    *price_out = price;
    if (price > 99999)
        *price_out = 99999;

    j = 0;
    if (unit->character == 2 || unit->character == 15) {
        factor = unit->yellow_cards * 7;
    } else {
        factor = 1;
        while (unit->level > gPardonTimeSteps[j] && gPardonTimeSteps[j] != 0) {
            j++;
            factor++;
        }
    }
    *battles_out = factor;
}
