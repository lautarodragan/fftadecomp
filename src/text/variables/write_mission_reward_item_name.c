/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080194E4.c; SHA256 ca73c465ae69e342ccaacbcbb80f9b3dc0fc4314bc0f6a9384d5ecffb1f0128a; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */
/* 0x080194E4 WriteMissionRewardItemName */
#include "text/text_variables.h"

extern u32 GetMissionProperty(u16 mission, u8 property) __asm__("func_080CE4DC");
extern s32 GetItemProperty(u16 item, u8 property) __asm__("func_080CA7A4");

enum { ITEM_PROPERTY_NAME = 0, LAST_ITEM = 375, FIRST_CARD_NAME = 0x7B };

u32 WriteMissionRewardItemName(u8 *output, u8 code)
{
    const TextMission *mission = gTextContext.subject.mission;
    u32 index;
    u32 hidden_property;
    u16 item;
    u16 name;

    if (code == 0x82) {
        index = 0;
        hidden_property = MISSION_TEXT_HIDE_ITEM_1;
    } else {
        index = 1;
        hidden_property = MISSION_TEXT_HIDE_ITEM_2;
    }
    if (GetMissionProperty(mission->mission, hidden_property)) {
        CopyText(output, gWords[WORD_UNKNOWN_REWARD]);
        return 0;
    }

    item = mission->reward_items[index];
    if (item == 0)
        name = NAME_NONE;
    else if (item <= LAST_ITEM)
        name = GetItemProperty(item, ITEM_PROPERTY_NAME);
    else
        name = item + FIRST_CARD_NAME;
    CopyText(output, gNames[name]);
    return 0;
}
