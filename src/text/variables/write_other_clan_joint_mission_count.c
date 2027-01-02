/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08019638.c
 * Original SHA-256: 575815a5a012da2db7a66b4e617a9d62374b5dc08c2e84b454668fe03e83fbf1
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08019638 WriteOtherClanJointMissionCount */
#include "text/text_variables.h"

enum { JOINT_MISSION_BITS = 16 };

u32 WriteOtherClanJointMissionCount(u8 *output)
{
    const TextClan *clan = gTextContext.subject.clan;
    u8 *cursor = output;
    s32 count = 0;
    s32 bit;

    for (bit = 0; bit < JOINT_MISSION_BITS; bit++) {
        if ((clan->joint_missions >> bit) & 1)
            count++;
    }
    if (count < 10)
        cursor += WriteTextSpace(cursor, DIGIT_WIDTH);
    WriteNumber(cursor, count);
    return 0;
}
