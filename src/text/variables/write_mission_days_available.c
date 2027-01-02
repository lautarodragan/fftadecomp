/* 0x0801920C WriteMissionDaysAvailable */
#include "text/text_variables.h"

extern u32 GetMissionProperty(u16 mission, u8 property) __asm__("func_080CE4DC");

enum { DAYS_UNLIMITED = 0xFF, DAYS_AFTER_NUMBER_BYTES = 8 };

/* Without a limit, a dash, and the word for days that follows is left out. */
u32 WriteMissionDaysAvailable(u8 *output)
{
    const TextMission *mission = gTextContext.subject.mission;
    u32 days = mission->days_available;

    if (mission->flags & MISSION_TAKEN_BITS) {
        days = (u8)GetMissionProperty(mission->mission, MISSION_TEXT_DAYS_AVAILABLE);
        if (days == 0)
            days = DAYS_UNLIMITED;
    }
    if (days == DAYS_UNLIMITED) {
        CopyText(output, gNames[NAME_NONE]);
        return DAYS_AFTER_NUMBER_BYTES;
    }
    WriteNumber(output, days);
    return 0;
}
