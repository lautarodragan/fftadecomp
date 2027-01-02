/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08018FF0.c
 * Original SHA-256: 3954461de231efc5bfc3d8431496808056963298ad44bdfcfec2a0d7fbe8c6d0
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08018FF0 WriteRequiredSkillName */
#include "text/text_variables.h"

extern u32 GetMissionProperty(u16 mission, u8 property) __asm__("func_080CE4DC");

enum { LEVEL_AFTER_SKILL_BYTES = 13 };

/* Without a skill, the level that follows is left out. */
u32 WriteRequiredSkillName(u8 *output)
{
    u16 word = GetMissionProperty(TEXT_MISSION, MISSION_TEXT_REQUIRED_SKILL);

    if (word != 0)
        word += WORD_FIRST_CLAN_SKILL - 1;
    CopyText(output, gWords[word]);
    if (word == 0)
        return LEVEL_AFTER_SKILL_BYTES;
    return 0;
}
