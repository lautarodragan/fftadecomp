/* 0x08018028 SetUpDialogKind */
#include "dialog/dialog.h"
#include "game/state.h"
#include "text/text_context.h"

extern const u8 *const gDialogTexts[];
extern const u8 *GetStoryTextBank(u32 entry);
extern u32 GetStoryTextNumber(u32 entry);
extern u32 GetMissionProperty(u16 mission, u8 property) __asm__("func_080CE4DC");
extern u8 ReadSaveByte(u16 index);
/* Without a judge, as in a jagd, a unit that is knocked out is lost. */
extern u8 HasNoJudge(u8 in_battle) __asm__("CanUseCurrentContent");

enum { MISSION_PROPERTY_TYPE = 2, MISSION_TYPE_DISPATCH = 3, SAVE_BYTE_LINK_BATTLE = 13 };

/* The look of each kind, and its text table. Changes *entry for a few kinds. */
const u8 *SetUpDialogKind(Dialog *dialog, u32 kind_arg, u16 *entry, u8 *prefix)
{
    u32 kind = (u8)kind_arg;
    const u8 *table = 0;
    u32 mission;
    u32 in_link_battle;

    *prefix = (u32)table;
    table = gDialogTexts[kind];
    switch (kind) {
    case DIALOG_MESSAGE:
    case DIALOG_BATTLE_MESSAGE:
        dialog->border_tile = 13;
        dialog->inner_tile = 3;
        dialog->window_flags = WINDOW_NOTICE;
        dialog->motion = WINDOW_AT_ONCE;
        dialog->palette = 11;
        dialog->options |= DIALOG_SAVE_BACKGROUND | DIALOG_LABEL_2;
        if (kind == DIALOG_BATTLE_MESSAGE || *entry == 37)
            dialog->options |= DIALOG_PAGE_SOUND;
        break;
    case DIALOG_SCENE:
    case DIALOG_SHOP:
    case DIALOG_SCENE_TEXT:
        if (kind == DIALOG_SCENE) {
            table = GetStoryTextBank(*entry);
            *entry = GetStoryTextNumber(*entry);
            dialog->window_flags = WINDOW_BUBBLE;
            dialog->motion = WINDOW_SLOWLY;
            dialog->portrait_side = DIALOG_PORTRAIT_LEFT;
        } else if (kind == DIALOG_SCENE_TEXT) {
            table = GetStoryTextBank(*entry);
            *entry = GetStoryTextNumber(*entry);
            dialog->window_flags = WINDOW_INVISIBLE;
        } else {
            dialog->window_flags = WINDOW_BUBBLE | WINDOW_BUBBLE_LEFT;
            dialog->motion = WINDOW_SLOWLY | WINDOW_GROW_LEFT;
            dialog->portrait_side = DIALOG_PORTRAIT_RIGHT;
        }
        dialog->silent = 0;
        dialog->speed = DIALOG_SPEED_NORMAL;
        dialog->time = DIALOG_GLYPH_TIME;
        dialog->border_tile = 21;
        dialog->inner_tile = 4;
        dialog->palette = 11;
        if (dialog->y == 0)
            dialog->y = 1;
        break;
    case DIALOG_MISSION_TEXT:
        dialog->window_flags = WINDOW_LEFT_CORNERS | WINDOW_RIGHT_CORNERS;
        dialog->options |= DIALOG_PAGE_SOUND | DIALOG_LABEL_24;
        dialog->back_keys = 2;
        break;
    case DIALOG_MISSION_PAGE:
        dialog->window_flags = WINDOW_LEFT_CORNERS | WINDOW_RIGHT_CORNERS;
        dialog->options |= DIALOG_LABEL_27;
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
    case DIALOG_HELP_COMMAND:
    case DIALOG_HELP_ABILITY:
    case DIALOG_HELP_SKILL_SET:
    case DIALOG_HELP_COMBO:
    case DIALOG_HELP_TOWN:
    case DIALOG_HELP_ITEM:
    case DIALOG_HELP_JOB:
    case DIALOG_HELP_LAW:
    case DIALOG_HELP_LAW_CARD:
    case DIALOG_HELP_MISSION_ITEM:
    case DIALOG_HELP_TRADE_GOOD:
        dialog->border_tile = 13;
        dialog->inner_tile = 3;
        dialog->window_flags = WINDOW_NOTICE;
        dialog->motion = WINDOW_AT_ONCE;
        dialog->palette = 11;
        dialog->options |= DIALOG_SAVE_BACKGROUND | DIALOG_LABEL_1 | DIALOG_PAGE_SOUND;
        break;
    case DIALOG_TEXT_6:
    case DIALOG_TEXT_7:
        dialog->window_flags = WINDOW_INVISIBLE;
        break;
    case DIALOG_TREASURE:
    case DIALOG_MISSION_RESULT:
    case 12:
    case 13:
    case 14:
    case DIALOG_FAREWELL:
        dialog->silent = 0;
        dialog->speed = DIALOG_SPEED_NORMAL;
        dialog->time = DIALOG_GLYPH_TIME;
        dialog->border_tile = 21;
        dialog->inner_tile = 4;
        dialog->window_flags = WINDOW_BUBBLE;
        dialog->motion = WINDOW_SLOWLY;
        dialog->palette = 11;
        dialog->portrait_side = DIALOG_PORTRAIT_LEFT;
        if (dialog->y == 0)
            dialog->y = 1;
        break;
    }
    if (gGame.settings.message_speed == MESSAGE_SPEED_FAST) {
        dialog->speed = DIALOG_SPEED_FAST;
        dialog->time = DIALOG_TIME_MAX;
    }
    return table;
}
