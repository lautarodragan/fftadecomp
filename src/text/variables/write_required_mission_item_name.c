/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08018EB4.c
 * Original SHA-256: 4d42a4b3d0db37e63af114b0886a874faf228df94d044db6f32e23e436f2d0aa
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08018EB4 WriteRequiredMissionItemName */
#include "text/text_variables.h"

extern u32 GetMissionProperty(u16 mission, u32 property) __asm__("func_080CE4DC");
extern const u8 *GetMissionItemName(u32 mission_item) __asm__("func_080CB524");

/* 0x16 and 0x17: the name. 0x24 and 0x25: in the colour of requirements, and with a note if
 * the mission uses the item up. */
u32 WriteRequiredMissionItemName(u8 *output, u8 code)
{
    u8 *cursor = output;
    u32 property = MISSION_TEXT_REQUIRED_ITEM_1;
    u16 mission_item;

    switch (code) {
    case 0x16:
    case 0x24:
        property = MISSION_TEXT_REQUIRED_ITEM_1;
        break;
    case 0x17:
    case 0x25:
        property = MISSION_TEXT_REQUIRED_ITEM_2;
        break;
    }

    mission_item = GetMissionProperty(TEXT_MISSION, property);
    if (mission_item == 0) {
        CopyText(cursor, gNames[NAME_NONE]);
    } else {
        u16 colored = 0;
        u32 colored_property = 0;

        switch (code) {
        case 0x24:
            colored_property = MISSION_TEXT_REQUIRED_ITEM_1;
            break;
        case 0x25:
            colored_property = MISSION_TEXT_REQUIRED_ITEM_2;
            break;
        }
        if (colored_property != 0)
            colored = GetMissionProperty(TEXT_MISSION, colored_property);
        if (colored != 0)
            cursor += WriteTextColor(cursor, TEXT_COLOR_REQUIRED);
        cursor += CopyText(cursor, GetMissionItemName(mission_item));
        if (colored_property != 0 && GetMissionProperty(TEXT_MISSION, colored_property + 1) != 0)
            cursor += CopyText(cursor, gWords[WORD_USED]);
        if (colored != 0)
            WriteTextColor(cursor, 0);
    }
    return 0;
}
