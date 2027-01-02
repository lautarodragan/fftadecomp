/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08019398.c
 * Original SHA-256: ce214ed9a597cb1295b27dc280aec43c7b4d5e2f5029b685902276272d0d749f
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08019398 WriteClanSkillLevel */
#include "text/text_variables.h"

/* gGame.clan_levels, reached from the code: 0x26 is the first skill. */
extern u8 gClanSkillsByCode[][2] __asm__("data_0200216A");

u32 WriteClanSkillLevel(u8 *output, u8 code)
{
    u8 *cursor = output;
    u8 *skill = gClanSkillsByCode[code];

    if (skill[0] < 10)
        cursor += WriteTextSpace(cursor, DIGIT_WIDTH);
    WriteNumber(cursor, skill[0]);
    return 0;
}
