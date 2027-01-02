#ifndef FFTA_TEXT_TEXT_VARIABLES_H
#define FFTA_TEXT_TEXT_VARIABLES_H

#include "text/text.h"
#include "text/text_context.h"

/* For the functions in src/text/variables. Each writes the text of one or several '@%'
 * codes and returns how many bytes after the code are left out, usually 0. */

/* Names of units, monsters, jobs, items and abilities, and the words of the menus. */
extern const u8 *const gNames[] __asm__("g_table_08526680");
extern const u8 *const gWords[] __asm__("g_table_085567F0");
extern const u8 *const gMissionNames[] __asm__("g_table_0855A64C");

enum { NAME_NONE = 0 };                 /* a dash */

enum Word {
    WORD_UNKNOWN_REWARD = 38,           /* four question marks */
    WORD_USED = 66,
    WORD_PAID = 68,
    WORD_NO_WEAPON = 75,                /* dashes */
    WORD_FIRST_CLAN_SKILL = 98,
    WORD_FIRST_TRADE_GOOD = 687,
    WORD_GIL = 732,
};

/* Numbers of GetMissionProperty (func_080CE4DC) for these texts. */
enum {
    MISSION_TEXT_DAYS_AVAILABLE = 16,
    MISSION_TEXT_GIL = 30,
    MISSION_TEXT_REQUIRED_ITEM_1 = 42,  /* and 43: is used up */
    MISSION_TEXT_REQUIRED_ITEM_2 = 44,  /* and 45 */
    MISSION_TEXT_REQUIRED_SKILL = 46,
    MISSION_TEXT_REQUIRED_SKILL_LEVEL = 47,
    MISSION_TEXT_REQUIRED_JOB = 48,
    MISSION_TEXT_HIDE_ITEM_1 = 61,      /* shown as WORD_UNKNOWN_REWARD */
    MISSION_TEXT_HIDE_ITEM_2 = 62,
    MISSION_TEXT_HIDE_CARD_1 = 63,
    MISSION_TEXT_HIDE_CARD_2 = 64,
};

#define MISSION_TAKEN_BITS 0x1C         /* TextMission.flags */

#define DIGIT_WIDTH 8                   /* numbers below 10 are moved right by this */
#define TEXT_COLOR_REQUIRED 3

/* The mission that the text is about. */
#define TEXT_MISSION \
    (gTextContext.subject.mission \
        ? gTextContext.subject.mission->mission : gTextContext.number_0c)

#endif
