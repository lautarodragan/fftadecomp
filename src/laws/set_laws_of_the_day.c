/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0802DA00.c; SHA256 6d7ead173bd611a86a09f72cff94ea8aafcc9452b3ff72c6023d1d0c0da5c58a; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */
/* 0x0802DA00 SetLawsOfTheDay */
#include "laws/functions.h"
#include "missions/mission_ids.h"

extern void (*const gClearBytes[])(void *destination, u32 size) __asm__("g_callbacks_0836D4B8");
extern u8 GetGameFlag(u16 flag) __asm__("func_080C9540");

/* The story allows a second and a third law. */
enum {
    FLAG_SECOND_LAW = 0x206,
    FLAG_THIRD_LAW = 0x211
};

/* Sets the laws of the battle that begins. Missions with their own laws get those;
 * all others get up to three laws in a row from gDayLaws, beginning with the day. */
void SetLawsOfTheDay(u8 first_day)
{
    const u16 *day_laws = gDayLaws[gGame.law_set];
    u8 day = first_day;
    Battle *battle = &gGame.battle;

    gClearBytes[0](battle->laws, sizeof(battle->laws));
    battle->law_count = 0;

    if (gGame.story_phase == 1)             /* before Ivalice: no laws */
        return;
    if (gGame.story_phase == 2) {           /* the first fight there */
        battle->laws[0] = LAW_ITEMS;
        battle->law_count = 1;
        battle->law_slots = battle->law_count + 1;
        return;
    }

    switch (battle->mission) {
    case MISSION_MAGE_TOURNEY:
        battle->laws[0] = LAW_CARDS;
        battle->laws[1] = LAW_ALL_BUT_COLOR_MAGIC;
        battle->law_count = 2;
        battle->law_slots = battle->law_count + 1;
        return;
    case MISSION_BATTLE_TOURNEY:
    case MISSION_CLAN_LEAGUE:
        battle->laws[0] = LAW_CARDS;
        battle->law_count = 1;
        battle->law_slots = battle->law_count + 1;
        return;
    case MISSION_SWIMMING_MEET:
        battle->laws[0] = LAW_CARDS;
        battle->laws[1] = LAW_TARGET_ALL;
        battle->law_count = 2;
        battle->law_slots = battle->law_count + 1;
        return;
    }

    battle->laws[0] = day_laws[day++];
    battle->law_count++;
    if (GetGameFlag(FLAG_SECOND_LAW)) {
        day = day < DAYS_PER_LAW_SET ? day : 0;
        battle->laws[1] = day_laws[day++];
        battle->law_count++;
    }
    if (GetGameFlag(FLAG_THIRD_LAW)) {
        day = day < DAYS_PER_LAW_SET ? day : 0;
        battle->laws[2] = day_laws[day];
        battle->law_count++;
    }
    battle->law_slots = battle->law_count + 1;      /* one free slot for a law card */
}
