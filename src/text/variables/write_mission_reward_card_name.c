/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08019574.c
 * Original SHA-256: 807ae0968449791892ffc63c93bf4c96389dfa24b75c0cd25a36d0ee0182245b
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08019574 WriteMissionRewardCardName */
#include "text/text_variables.h"

extern u32 GetMissionProperty(u16 mission, u32 property) __asm__("func_080CE4DC");
extern u8 GetGameFlag(u16 flag) __asm__("func_080C9540");
extern const u8 *GetLawCardName(u32 card) __asm__("func_080CB4E0");

enum { GAME_FLAG_LAW_CARDS = 0x207 };

u32 WriteMissionRewardCardName(u8 *output, u8 code)
{
    const TextMission *mission = gTextContext.subject.mission;
    u32 index;
    u32 hidden_property;
    const u8 *text;

    if (code == 0x84) {
        index = 0;
        hidden_property = MISSION_TEXT_HIDE_CARD_1;
    } else {
        index = 1;
        hidden_property = MISSION_TEXT_HIDE_CARD_2;
    }
    if (GetMissionProperty(mission->mission, hidden_property)) {
        text = gWords[WORD_UNKNOWN_REWARD];
    } else {
        u8 card = mission->reward_cards[index];

        if (!card || !GetGameFlag(GAME_FLAG_LAW_CARDS))
            text = gNames[NAME_NONE];
        else
            text = GetLawCardName(card);
    }
    CopyText(output, text);
    return 0;
}
