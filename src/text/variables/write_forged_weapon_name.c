/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/080199EC.c
 * Original SHA-256: 1148b1d7c3f0f929c4309ea7b88a378adce6d2b1089368296867cc3d202cfa37
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x080199EC WriteForgedWeaponName */
#include "text/text_variables.h"

extern u16 GetMissionItemOfByte(u8 byte) __asm__("func_080CB4A4");
extern const u8 *GetMissionItemName(u32 mission_item) __asm__("func_080CB524");

enum { NAME_WIDTH = 88 };

/* Filled up to NAME_WIDTH pixels. */
u32 WriteForgedWeaponName(u8 *output, u8 code)
{
    const u8 *record = (const u8 *)gTextContext.subject.mission;
    u8 *cursor = output;
    u16 mission_item = GetMissionItemOfByte(*(record + code - 0x34));
    const u8 *name;

    if (mission_item == 0)
        name = gWords[WORD_NO_WEAPON];
    else
        name = GetMissionItemName(mission_item);
    cursor += CopyText(cursor, name);
    WriteTextSpace(cursor, (s8)(NAME_WIDTH - MeasureTextWidth(name)));
    return 0;
}
