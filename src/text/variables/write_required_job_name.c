/* 0x0801904C WriteRequiredJobName */
#include "text/text_variables.h"

extern u32 GetMissionProperty(u16 mission, u8 property) __asm__("func_080CE4DC");
extern u8 FindJobByNumber(u8 number) __asm__("func_080C9400");
extern u32 GetJobProperty(u8 job, u8 unused, u8 property) __asm__("func_080C8570");

enum { JOB_PROPERTY_NAME = 0 };

u32 WriteRequiredJobName(u8 *output)
{
    u32 job = FindJobByNumber(GetMissionProperty(TEXT_MISSION, MISSION_TEXT_REQUIRED_JOB));
    u16 name = GetJobProperty(job, job, JOB_PROPERTY_NAME);

    CopyText(output, gNames[name]);
    return 0;
}
