/* 0x080192C0 WriteBroughtMissionItemName */
#include "text/text_variables.h"

extern u32 GetMissionProperty(u16 mission, u8 property) __asm__("func_080CE4DC");
extern u16 GetMissionItemOfByte(u8 byte) __asm__("func_080CB4A4");
extern const u8 *GetMissionItemName(u32 mission_item) __asm__("func_080CB524");

/* What the party took on a dispatch mission, in colour if the mission needs an item. */
u32 WriteBroughtMissionItemName(u8 *output, u8 code)
{
    const TextMission *mission = gTextContext.subject.mission;
    u8 *cursor = output;
    const u8 *brought = (const u8 *)mission + code;
    u16 mission_item = GetMissionItemOfByte(brought[-0x1E]);
    u8 property;
    u16 required;

    if (mission_item == 0) {
        CopyText(cursor, gNames[NAME_NONE]);
        return 0;
    }

    property = 0;
    switch (code) {
    case 0x22:
        property = MISSION_TEXT_REQUIRED_ITEM_1;
        break;
    case 0x23:
        property = MISSION_TEXT_REQUIRED_ITEM_2;
        break;
    }

    required = GetMissionProperty(mission->mission, property);
    if (required != 0)
        cursor += WriteTextColor(cursor, TEXT_COLOR_REQUIRED);
    cursor += CopyText(cursor, GetMissionItemName(mission_item));
    if (GetMissionProperty(mission->mission, (u8)(property + 1)) != 0)
        cursor += CopyText(cursor, gWords[WORD_USED]);
    if (required != 0)
        WriteTextColor(cursor, 0);
    return 0;
}
