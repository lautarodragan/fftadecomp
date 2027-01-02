/* 0x08134A10 GiveCard */
#include "laws/functions.h"
typedef int s32;

enum Card {
    CARD_YELLOW = 1,
    CARD_RED = 2,
    CARD_RED_AT_ONCE = 3        /* also for a unit without a yellow card */
};

extern s32 UnitHasYellowCard(const Unit *unit) __asm__("UnitField27HasBit6");
extern s32 UnitIsLeader(const Unit *unit) __asm__("UnitField27HasBit14");
extern u8 ReadSaveByte(u16 index);

/* The judge shows a card to `unit` for the law in slot law_slot - 1. Returns the
 * card that was given: a second yellow card is red, and a leader only gets yellow. */
u32 GiveCard(Unit *unit, u32 unused1, u32 unused2, u32 unused3, u32 unused4, u32 unused5,
             u8 card, u32 unused7, u8 law_slot)
{
    s32 slot;

    if (law_slot == 0)
        return 0;
    slot = law_slot - 1;
    if ((u8)UnitHasYellowCard(unit) != 0 && card != CARD_RED_AT_ONCE)
        card = CARD_RED;
    if (card == CARD_YELLOW || (u8)UnitIsLeader(unit) == 0)
        RecordLawViolation(unit->violation_id, gGame.battle.laws[slot], card != CARD_YELLOW);
    unit->judge_points = 0;
    if ((u8)UnitIsLeader(unit) != 0)
        card = CARD_YELLOW;
    if (card != CARD_YELLOW) {
        if (unit->red_cards <= 8 && (u8)ReadSaveByte(13) != 1)
            unit->red_cards++;
        unit->flags |= UNIT_FLAG_YELLOW_CARD | UNIT_FLAG_RED_CARD | UNIT_FLAG_IN_PRISON;
        unit->sentence_battles = GetSentenceBattles(unit);
    } else {
        if (unit->yellow_cards <= 8 && (u8)ReadSaveByte(13) != 1)
            unit->yellow_cards++;
        unit->flags |= UNIT_FLAG_YELLOW_CARD;
    }
    return card;
}
