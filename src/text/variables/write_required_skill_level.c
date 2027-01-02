/* 0x080190A8 WriteRequiredSkillLevel */
#include "text/text_variables.h"

extern u32 GetMissionProperty(u16 mission, u8 property) __asm__("func_080CE4DC");

u32 WriteRequiredSkillLevel(u8 *output)
{
    if ((u16)GetMissionProperty(TEXT_MISSION, MISSION_TEXT_REQUIRED_SKILL) != 0)
        WriteNumber(output, GetMissionProperty(TEXT_MISSION, MISSION_TEXT_REQUIRED_SKILL_LEVEL));
    else
        CopyText(output, gWords[0]);
    return 0;
}
