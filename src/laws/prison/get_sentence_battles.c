/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080D2F0C.c
 * Original SHA-256: 17570c17ed59dfb5cf30d929a86967245b598ac32ec4f6af7e5e8ce278129e8c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x080D2F0C GetSentenceBattles */
#include "laws/functions.h"

u16 GetSentenceBattles(const Unit *unit)
{
    return (unit->yellow_cards + unit->red_cards * 2) / 2 + 1;
}
