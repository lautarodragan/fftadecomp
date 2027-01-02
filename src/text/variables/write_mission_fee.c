/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08019120.c
 * Original SHA-256: 533e4dc9b43076875544ae2a53955c584cd3c76253f53b9f81e5b8c50eac78cf
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08019120 WriteMissionFee */
#include "text/text_variables.h"

extern u8 GetClanLevelOfSet(u8 number) __asm__("func_08036350");
extern u8 CountFreedAreas(void) __asm__("func_080CECF4");
extern u32 GetMissionFee(u16 mission, u8 level, u8 areas) __asm__("func_080CEC78");

/* Nothing to pay for a mission that is taken: then the word for it. */
u32 WriteMissionFee(u8 *output)
{
    TextContext *context = &gTextContext;
    const TextMission *mission = context->subject.mission;
    u8 *cursor = output;

    if (!(mission->flags & MISSION_TAKEN_BITS)) {
        CopyText(cursor, gWords[WORD_PAID]);
    } else {
        u16 number = mission->mission;
        /* 0x02001F69, an unnamed byte of gGame */
        u8 level = GetClanLevelOfSet(((u8 *)context)[-0x167]);
        u8 areas = CountFreedAreas();
        u16 fee = GetMissionFee(number, level, areas);
        u16 length = WriteNumber(cursor, fee);

        cursor += length;
        CopyText(cursor, gWords[WORD_GIL]);
    }
    return 0;
}
