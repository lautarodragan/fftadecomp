/* 0x080194A8 WriteMissionGil */
#include "text/text_variables.h"

extern u32 GetMissionProperty(u16 mission, u8 property) __asm__("func_080CE4DC");

u32 WriteMissionGil(u8 *output)
{
    WriteNumber(output, GetMissionProperty(TEXT_MISSION, MISSION_TEXT_GIL));
    return 0;
}
