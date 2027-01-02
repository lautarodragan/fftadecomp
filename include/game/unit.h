#ifndef FFTA_GAME_UNIT_H
#define FFTA_GAME_UNIT_H

#include "ffta/unsigned_types.h"

/* A unit, 0x108 bytes. gGame holds 24 of the clan and gBattle 12 of the other side.
 * Only reviewed fields have names; see docs/naming.md before adding one. */
typedef struct Unit {
    const u8 *name;
    u8 character;               /* 0: no unit */
    u8 unknown_05[2];
    u8 job;
    u8 unknown_08;
    u8 level;
    u8 experience;
    u8 unknown_0b[0x18 - 0x0B];
    u16 hp;                     /* 0: knocked out */
    u16 max_hp;
    u16 mp;
    u16 max_mp;
    u16 unknown_20[4];
    u16 flags;                  /* enum UnitFlag */
    u16 equipment[5];
    u8 unknown_34[0xD6 - 0x34];
    u16 judge_points;
    u8 unknown_d8[0xF0 - 0xD8];
    u8 sentence_battles;        /* in prison for this many battles */
    u8 unknown_f1[0x102 - 0xF1];
    u8 red_cards;               /* on record, up to 9 */
    u8 yellow_cards;
    u8 violation_id;            /* LawViolation.unit_id of this unit, 0xFF: none */
    u8 unknown_105[3];
} Unit;

enum UnitFlag {
    UNIT_FLAG_IN_PRISON = 0x0008,
    UNIT_FLAG_SERVING_PARDON = 0x0010,
    UNIT_FLAG_RED_CARD = 0x0020,        /* in this battle */
    UNIT_FLAG_YELLOW_CARD = 0x0040,     /* in this battle; the next one is red */
    UNIT_FLAG_LEADER = 0x4000,          /* never sent off, immune to several effects */
    UNIT_FLAG_OTHER_SIDE = 0x8000
};

typedef char UnitSizeCheck[sizeof(Unit) == 0x108 ? 1 : -1];
typedef char UnitJudgePointsCheck[(u32)&((Unit *)0)->judge_points == 0xD6 ? 1 : -1];
typedef char UnitSentenceCheck[(u32)&((Unit *)0)->sentence_battles == 0xF0 ? 1 : -1];
typedef char UnitRedCardsCheck[(u32)&((Unit *)0)->red_cards == 0x102 ? 1 : -1];

#endif
