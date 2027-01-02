/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0802E0DC.c
 * Original SHA-256: fb1ce16821510cefdde9abd11b1a7f7f6a54baae951f04fe216ce319a72e8e1e
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x0802E0DC DrawLawRowIcons */
#include "laws/functions.h"
#include "laws/law_window.h"

extern void DrawSprite(const void *image, s32 x, s32 y, u8, u8, u8, u8, u8, u32, u8, u32) __asm__("func_08001CF0");

void DrawLawRowIcons(void)
{
    s32 i;

    if (gLawWindow && gLawWindow->card_list_open) {
        for (i = 0; i < gGame.battle.law_slots; i++) {
            LawRowIcon *icon = &gLawWindow->row_icons[i];

            if (icon->image)
                DrawSprite(icon->image, icon->x, icon->y,
                           0, 0, 0, 0, 0, 0, 0, 0);
        }
    }
}
