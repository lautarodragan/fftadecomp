/* 0x080198D4 WriteForgedWeaponGrade */
#include "text/text_variables.h"
#include "text/forged_weapon.h"

extern const u8 *const gElementWords[] __asm__("data_08391850");
extern int GetGlyphWidth(u32 glyph);

enum { WORD_GRADES = 9, GRADE_WIDTH = 16 };

static inline u8 GetWeaponOfCode(u8 code)
{
    u8 which = 1;

    if (code <= 0x4D)
        which = 0;
    return which;
}

/* One glyph, six grades for the bonus 0 to 2, 5, 8, 11, 14 and more, in 16 pixels. */
int WriteForgedWeaponGrade(u8 *output, u8 code)
{
    u8 grade[3];
    const struct ForgedWeapons *weapons = gForgedWeapons;
    u8 *cursor = output;
    u8 which = GetWeaponOfCode(code);
    const u8 *items = weapons->items;
    u8 item = items[which];

    if (item == 0) {
        const u8 *text = gNames[NAME_NONE];
        u16 glyph;

        cursor += CopyText(cursor, text);
        glyph = (text[0] << 8) | text[1];
        WriteTextSpace(cursor, GRADE_WIDTH - GetGlyphWidth((s16)glyph & 0x7FFF));
        return 0;
    } else {
        const MissionItem *weapon = &gMissionItems[item];
        u8 bonus = 0;
        const u8 *glyphs;
        u16 glyph;

        switch (code) {
        case 0x4A:
        case 0x4F:
            bonus = weapon->attack;
            break;
        case 0x4C:
        case 0x51:
            bonus = weapon->defense;
            break;
        case 0x4B:
        case 0x50:
            bonus = weapon->magic_power;
            break;
        case 0x4D:
        case 0x52:
            bonus = weapon->magic_resistance;
            break;
        }

        glyphs = gElementWords[WORD_GRADES];
        if (bonus > 2) {
            if (bonus <= 5)
                glyphs += 2;
            else if (bonus <= 8)
                glyphs += 4;
            else if (bonus <= 11)
                glyphs += 6;
            else if (bonus <= 14)
                glyphs += 8;
            else
                glyphs += 10;
        }
        grade[0] = glyphs[0];
        grade[1] = glyphs[1];
        grade[2] = 0;
        cursor += CopyText(cursor, grade);
        glyph = (grade[0] << 8) | grade[1];
        WriteTextSpace(cursor, GRADE_WIDTH - GetGlyphWidth((s16)glyph & 0x7FFF));
        return 0;
    }
}
