/* 0x080197BC WriteRewardName */
#include "text/text_variables.h"

extern s32 GetItemProperty(u16 item, u8 property) __asm__("func_080CA7A4");

enum { ITEM_PROPERTY_NAME = 0 };

extern u16 GetMissionItemOfByte(u8 byte) __asm__("func_080CB4A4");
extern const u8 *GetMissionItemName(u16 mission_item) __asm__("func_080CB524");
extern const u8 *GetLawCardName(u16 card) __asm__("func_080CB4E0");

u32 WriteRewardName(u8 *output)
{
    u32 reward = gTextContext.object.reward;
    u16 kind = reward >> 16;
    u16 number = reward;
    const u8 *name;

    switch (kind) {
    case TEXT_REWARD_MISSION_ITEM:
        name = GetMissionItemName(GetMissionItemOfByte((u8)number));
        break;
    case TEXT_REWARD_LAW_CARD:
        name = GetLawCardName(number);
        break;
    default:
        name = gNames[GetItemProperty(number, ITEM_PROPERTY_NAME)];
        break;
    }
    CopyText(output, name);
    return 0;
}
