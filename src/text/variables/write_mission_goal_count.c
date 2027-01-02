/* 0x08019268 WriteMissionGoalCount */
#include "text/text_variables.h"

/* Bits 10 to 17 of the mission. */
struct MissionGoal {
    u32 mission : 10;
    u32 count : 8;
    u32 unknown_bits : 14;
} __attribute__((packed));

u32 WriteMissionGoalCount(u8 *output)
{
    const struct MissionGoal *goal = (const struct MissionGoal *)gTextContext.subject.mission;

    WriteNumber(output, (u8)goal->count);
    return 0;
}
