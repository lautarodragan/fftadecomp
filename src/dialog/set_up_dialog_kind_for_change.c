/* 0x080182CC SetUpDialogKindForChange */
#include "dialog/dialog.h"
#include "game/state.h"
#include "text/text_context.h"

extern const u8 *const gDialogTexts[];
extern u32 GetMissionProperty(u16 mission, u8 property) __asm__("func_080CE4DC");
extern u8 ReadSaveByte(u16 index);
/* Without a judge, as in a jagd, a unit that is knocked out is lost. */
extern u8 HasNoJudge(u8 in_battle) __asm__("CanUseCurrentContent");

enum { MISSION_PROPERTY_TYPE = 2, MISSION_TYPE_DISPATCH = 3, SAVE_BYTE_LINK_BATTLE = 13 };

/* The part of SetUpDialogKind that a new text in the same window needs. */
const u8 *SetUpDialogKindForChange(Dialog *dialog, u8 kind, u16 *entry)
{
    const u8 *table = gDialogTexts[kind];

    switch (kind) {
    case DIALOG_MESSAGE:
    case DIALOG_BATTLE_MESSAGE:
        dialog->speed = DIALOG_SPEED_FAST;
        dialog->time = DIALOG_TIME_MAX;
        break;
    case DIALOG_MISSION_PAGE: {
        u16 mission;
        u32 in_link_battle;

        dialog->speed = DIALOG_SPEED_FAST;
        dialog->time = DIALOG_TIME_MAX;
        if (gTextContext.subject.mission != 0)
            mission = gTextContext.subject.mission->mission;
        else
            mission = gTextContext.number_0c;
        if (GetMissionProperty(mission, MISSION_PROPERTY_TYPE) == MISSION_TYPE_DISPATCH) {
            switch (*entry) {
            case 1:
                *entry = 10;
                break;
            case 2:
                *entry = 11;
                break;
            }
        }
        if (gTextContext.mode == 4) {
            in_link_battle = (ReadSaveByte(SAVE_BYTE_LINK_BATTLE) == 1);
            switch (*entry) {
            case 0:
                if (gTextContext.use_script_text != 0) {
                    if (HasNoJudge(1) != 0)
                        *entry = 15;
                    else
                        *entry = 13;
                }
                break;
            case 3:
                if (in_link_battle == 0)
                    *entry = 12;
                else
                    *entry = 16;
                break;
            case 4:
                if (in_link_battle == 0) {
                    if (HasNoJudge(1) != 0)
                        *entry = 15;
                    else
                        *entry = 13;
                }
                break;
            }
        }
        break;
    }
    case DIALOG_SCENE:
    case DIALOG_SHOP:
    case DIALOG_TREASURE:
    case DIALOG_MISSION_RESULT:
    case 12:
    case 13:
    case 14:
    case DIALOG_FAREWELL:
        dialog->silent = 0;
        dialog->speed = DIALOG_SPEED_NORMAL;
        dialog->time = DIALOG_GLYPH_TIME;
        break;
    default:
        break;
    }
    if (gGame.settings.message_speed == MESSAGE_SPEED_FAST) {
        dialog->speed = DIALOG_SPEED_FAST;
        dialog->time = DIALOG_TIME_MAX;
    }
    return table;
}
