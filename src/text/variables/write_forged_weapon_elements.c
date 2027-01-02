/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801984C.c
 * Original SHA-256: d3fd164ffd92ace2f2092c46329ddcaea62f3d852c5bff7b0d234208f4933d81
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0801984C WriteForgedWeaponElements */
#include "text/text_variables.h"
#include "text/forged_weapon.h"

extern const u8 *const gElementWords[] __asm__("data_08391850");

enum { ELEMENTS = 8, WORD_SEPARATOR = 8 };

static inline u8 GetWeaponOfCode(u8 code)
{
    return code != 0x49;
}

/* The words of the elements with a separator between them. */
int WriteForgedWeaponElements(u8 *output, u8 code)
{
    const struct ForgedWeapons *weapons = gForgedWeapons;
    u8 *cursor = output;
    u8 which = GetWeaponOfCode(code);
    const u8 *items = weapons->items;
    u8 item = items[which];

    if (item) {
        const MissionItem *weapon = &gMissionItems[item];

        if (weapon->elements) {
            int i = 0;
            const u8 *const *words = gElementWords;
            const u8 *const *word = words;

            for (; i < ELEMENTS; word++, i++) {
                if ((weapon->elements >> i) & 1) {
                    cursor += CopyText(cursor, *word);
                    cursor += CopyText(cursor, words[WORD_SEPARATOR]);
                }
            }
            cursor[-2] = 0;
        }
    }
    return 0;
}
