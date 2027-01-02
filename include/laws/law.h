#ifndef FFTA_LAWS_LAW_H
#define FFTA_LAWS_LAW_H

#include "ffta/unsigned_types.h"

/* A law forbids one kind of action. Law numbers are also card numbers:
 *
 *   1-0x55      the law, and the law card that adds it
 *   0x56-0xAA   the antilaw card that removes law (card - 0x55)
 *   0xAB-0xB0   the antilaw card that removes every law of grade (card - 0xAA)
 *   0xB1        the antilaw card that removes all laws
 */
#define LAW_NONE 0
#define LAW_ITEMS 0x14
#define LAW_COPYCAT 0x21
#define LAW_FIGHT 0x22
#define LAW_TARGET_ALL 0x24
#define LAW_CARDS 0x53
#define LAW_ALL_BUT_COLOR_MAGIC 0x54
#define LAW_LAST 0x55
#define ANTILAW_OF_LAW 0x55         /* antilaw card = law + this */
#define ANTILAW_OF_LAW_LAST 0xAA
#define ANTILAW_OF_GRADE 0xAA       /* antilaw card = grade + this */
#define ANTILAW_OF_GRADE_LAST 0xB0

#define DAYS_PER_LAW_SET 20
#define ACTIVE_LAWS_MAX 4
#define CARRIED_LAW_CARDS_MAX 20
#define VIOLATIONS_MAX 24

/* What an action must be to break the law. Parameters are in Law.parameters;
 * up to seven alternatives, 0 ends nothing and is skipped. */
enum LawCondition {
    LAW_CONDITION_ABILITY_SET = 1,        /* skill set of the acting unit */
    LAW_CONDITION_ELEMENT = 2,
    LAW_CONDITION_PROPERTY_12_TO_15 = 3,  /* only in four laws that are never used */
    LAW_CONDITION_GANGING_UP = 4,
    LAW_CONDITION_HP_AT_TURN_END = 5,     /* percent */
    LAW_CONDITION_COPYCAT = 6,            /* same action as the one before */
    LAW_CONDITION_FIGHT = 7,
    LAW_CONDITION_TARGET_AREA = 8,
    LAW_CONDITION_TARGET_ALL = 9,
    LAW_CONDITION_WEAPON = 10,            /* weapon type */
    LAW_CONDITION_DAMAGE_BELOW = 11,
    LAW_CONDITION_DAMAGE_ABOVE = 12,
    LAW_CONDITION_HEALING_BELOW = 13,
    LAW_CONDITION_HEALING_ABOVE = 14,
    LAW_CONDITION_STATUS = 15,
    LAW_CONDITION_ANY_STATUS = 16,
    LAW_CONDITION_TARGET_RACE = 17,
    LAW_CONDITION_LAW_CARDS = 19,         /* checked where cards are used */
    LAW_CONDITION_NOT_ABILITY_SET = 20
};

/* Which cards there are for a law. The other bits are not understood yet. */
enum LawCardSource {
    ANTILAW_CARD_EXISTS = 0x40,
    LAW_CARD_EXISTS = 0x80
};

/* When breaking the law is a red card at once. A second yellow card is red for all. */
enum RedCardRule {
    RED_CARD_NEVER = 0,
    RED_CARD_ON_KO = 1,
    RED_CARD_ON_KO_OR_KO_ABILITY = 2      /* 3 does the same */
};

/* What a unit loses after the battle, one for every card. */
enum Sentence {
    SENTENCE_STAT = 1,
    SENTENCE_CAPTURED_MONSTER = 2,
    SENTENCE_ITEM = 3,
    SENTENCE_LAW_CARDS = 4,
    SENTENCE_ABILITY_POINTS = 5,
    SENTENCE_EQUIPMENT = 6,
    SENTENCE_CLAN_SERVICE = 7,
    SENTENCE_GIL = 8
};

typedef struct Law {
    u8 grade;               /* R1 to R6; 7: only missions set it */
    u8 recommended;         /* the action that earns judge points while this law holds */
    u16 card_sources;       /* enum LawCardSource */
    u8 condition;           /* enum LawCondition */
    u8 parameters[7];
    u8 red_card_rule;       /* enum RedCardRule */
    u8 sentence;            /* enum Sentence */
    u8 trade_category;      /* the card trader favours two categories at a time */
    u8 unused_0f;
} Law;

typedef char LawSizeCheck[sizeof(Law) == 16 ? 1 : -1];

/* One card. unit_id is Unit.violation_id, so 16 units can be told apart. */
typedef struct LawViolation {
    u16 unit_id : 4;
    u16 law : 7;            /* 0: free entry */
    u16 red_card : 1;
    u16 sentence : 4;       /* copied from the law */
    u16 severity : 3;       /* 0-3, from the unit's record */
    u16 unused_13 : 5;
    u8 unused_03;
} __attribute__((packed)) LawViolation;

typedef char LawViolationSizeCheck[sizeof(LawViolation) == 4 ? 1 : -1];

extern const Law gLaws[];
/* The same memory as gBattle.violations; some functions load this address directly. */
extern LawViolation gLawViolations[];
/* Laws of 20 days each; the story selects the set. */
extern const u16 gDayLaws[][DAYS_PER_LAW_SET];

/* Cards 0xAB and up. */
typedef struct GradeCard {
    u8 grade;
    u8 unknown_01[3];
} GradeCard;

extern const GradeCard gGradeCards[];

#endif
