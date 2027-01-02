/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08013C20.c
 * Original SHA-256: 7117b5694028f7e57a58073fe4bee8dda4c3fd2c5a7abda722845856a2c87537
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08013C20 ExpandMissionTextVariable */
#include "text/text_variables.h"
#include "game/state.h"

extern u32 GetMissionProperty(u16 mission, u32 property) __asm__("func_080CE4DC");
extern u16 GetCurrentMissionOrVariant(void);

typedef struct {
    u8 unknown_00[0x22];
    u8 goal;
    u8 unknown_23[5];
} BattleGoalView;

extern const BattleGoalView gBattleGoals[] __asm__("g_table_0854CD54");

extern u8 gMissionVariableText[];

extern const u8 gMissionLocationMaps[] __asm__("data_084EF3F4");
extern const u8 gMissionDescriptions[] __asm__("data_084A002C");
extern const u8 gMoreMissionDescriptions[] __asm__("data_084AADFC");
extern const u8 gMissionRules[] __asm__("data_084B83A0");

enum {
    WORKSPACE = 0x200,
    FIRST_LOCATION_CODE = 0x90,
    LAST_LOCATION_CODE = 0xAC,
    DESCRIPTIONS_IN_FIRST_TABLE = 200,
    LAST_DESCRIPTION_IN_FIRST_TABLE = 199,
    END_BYTES = 3,          /* each entry ends with '@c' and 0 */
};

enum {
    MISSION_TEXT_TYPE = 2,
    MISSION_TEXT_HOW_TO_CLEAR = 0x11,
    MISSION_TEXT_RULES = 0x12,
    MISSION_TEXT_CAN_CANCEL = 0x37,
    MISSION_TYPE_DISPATCH = 3,
};

#define LOAD(table, entry) \
    LoadText(gMissionVariableText, table, gMissionVariableText + WORKSPACE, entry, 0, 0)

/* Writes the text to gMissionVariableText and returns its length without the end. */
u16 ExpandMissionTextVariable(u8 code)
{
    u16 length = 0;

    switch (code) {
    case FIRST_LOCATION_CODE ... LAST_LOCATION_CODE:
        length = LOAD(gMissionLocationMaps, (u16)(code - FIRST_LOCATION_CODE));
        break;

    case 0x80: {        /* what the mission is about */
        u16 entry;
        const u8 *table;

        if (gTextContext.subject.mission)
            entry = gTextContext.subject.mission->mission - 1;
        else
            entry = gTextContext.number_0c - 1;
        if (entry > LAST_DESCRIPTION_IN_FIRST_TABLE) {
            table = gMoreMissionDescriptions;
            entry -= DESCRIPTIONS_IN_FIRST_TABLE;
        } else {
            table = gMissionDescriptions;
        }
        length = LOAD(table, entry);
        break;
    }

    case 0x87: {        /* To Clear: win, or days, battles or enemies, and how many to go */
        u32 mission = TEXT_MISSION;
        u8 entry = GetMissionProperty(mission, MISSION_TEXT_HOW_TO_CLEAR);

        if ((gTextContext.subject.mission->flags & MISSION_TAKEN_BITS) == 0 && entry != 0)
            entry += 4;
        length = LOAD(gMissionRules, entry);
        break;
    }

    case 0x13: {        /* whether it can be cancelled */
        u32 mission;
        u8 entry;

        mission = TEXT_MISSION;
        if (GetMissionProperty(mission, MISSION_TEXT_TYPE) == MISSION_TYPE_DISPATCH) {
            entry = 10;
        } else {
            mission = TEXT_MISSION;
            if (GetMissionProperty(mission, MISSION_TEXT_CAN_CANCEL) != 0)
                entry = 8;
            else
                entry = 9;
        }
        length = LOAD(gMissionRules, entry);
        break;
    }

    case 0x89: {        /* rules of a special battle */
        u32 mission = TEXT_MISSION;
        u8 entry = GetMissionProperty(mission, MISSION_TEXT_RULES) + 11;

        length = LOAD(gMissionRules, entry);
        break;
    }

    case 0x55: {        /* To win */
        u8 entry = 16;
        u16 mission = GetCurrentMissionOrVariant();
        u32 offset = mission * sizeof(BattleGoalView);
        const BattleGoalView *battle = (const BattleGoalView *)((const u8 *)gBattleGoals + offset);

        switch (battle->goal) {
        case 0:
            entry = 15;
            break;
        case 1:
            break;
        case 3:
            entry = 18;
            break;
        case 2:
            entry = 17;
            break;
        }
        length = LOAD(gMissionRules, entry);
        break;
    }

    case 0x56: {        /* You lose if: two battles with a guest or a judge */
        u8 entry = 0;

        switch (gGame.battle.region) {
        case 8:
            entry = 20;
            break;
        case 0x31:
        case 0x39:
            entry = 19;
            break;
        }
        if (entry == 0) {
            length = END_BYTES;
            break;
        }
        length = LOAD(gMissionRules, entry);
        break;
    }
    }
    return length - END_BYTES;
}
