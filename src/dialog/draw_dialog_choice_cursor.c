/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08013060.c
 * Original SHA-256: 5eb5e196786310bf02337152dc1a6e6b97f9e287801c43b1a142b85d692adc61
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08013060 DrawDialogChoiceCursor */
#include "dialog/dialog.h"

extern const u8 gDialogMarkDurations[];
extern const u8 gListMarkImage[];
extern void DrawFrontSprite(const void *image, s32 x, s32 y, s32 object_mode, s32 mosaic,
                      s32 color_mode, s32 flip_x, s32 flip_y, s32 tile, s32 priority,
                      s32 palette);

void DrawDialogChoiceCursor(void)
{
    if (gDialog->options & DIALOG_SHOW_ARROW) {
        if (gDialog->arrow_timer++ >= gDialogMarkDurations[gDialog->arrow_phase]) {
            gDialog->arrow_phase++;
            if (gDialog->arrow_phase > 2)
                gDialog->arrow_phase = 0;
            gDialog->arrow_timer = 0;
        }
        DrawFrontSprite(gListMarkImage,
                  gDialog->choice * (gDialog->choice_width + 11) + gDialog->arrow_x,
                  gDialog->arrow_y, 0, 0, 0, 0, 0,
                  gDialog->arrow_phase + gDialog->cursor_tile, 0, 0);
    }
}
