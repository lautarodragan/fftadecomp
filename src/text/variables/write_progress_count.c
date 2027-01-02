/* 0x080193FC WriteFreedAreaCount */
/* 0x08019430 WriteMissionCount */
#include "text/text_variables.h"

extern u8 CountFreedAreas(void) __asm__("func_080CECF4");
extern u16 CountClearedMissions(void) __asm__("func_080CE8A8");
extern u16 GetMissionCountGoal(void) __asm__("func_080CED2C");

enum { AREA_COUNT = 30 };

/* Both write nothing when all are done. */
#if defined(STATUS_RECORD_COUNT)

u32 WriteFreedAreaCount(u8 *output)
{
    u8 count = CountFreedAreas();

    if (count != AREA_COUNT) {
        if (count < 10)
            output += WriteTextSpace(output, DIGIT_WIDTH);
        WriteNumber(output, count);
    }
    return 0;
}

#elif defined(DISTINCT_SELECTED_COUNT)

u32 WriteMissionCount(u8 *output)
{
    u16 count = CountClearedMissions();

    if (count != GetMissionCountGoal()) {
        if (count < 100)
            output += WriteTextSpace(output, DIGIT_WIDTH);
        if (count < 10)
            output += WriteTextSpace(output, DIGIT_WIDTH);
        WriteNumber(output, count);
    }
    return 0;
}

#endif
