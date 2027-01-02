/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08012FD8.c
 * Original SHA-256: 0dbd872108c49853a63de1d798be4761224a8e39c5d3469ed8820d5fa97a3002
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08012FD8 DrawDialogMoreArrow */
#include "dialog/dialog.h"

extern const u8 gDialogArrowBounce[];
extern const u8 gDialogArrowImage[];
extern void DrawFrontSprite(const void *image, s32 x, s32 y, s32 object_mode, s32 mosaic,
                      s32 color_mode, s32 flip_x, s32 flip_y, s32 tile, s32 priority,
                      s32 palette);

void DrawDialogMoreArrow(void)
{
    if (gDialog->options & DIALOG_SHOW_ARROW) {
        s8 offset = gDialogArrowBounce[gDialog->arrow_phase++] + 10;

        if (gDialog->window_flags & WINDOW_BUBBLE)
            offset -= 4;
        DrawFrontSprite(gDialogArrowImage, gDialog->arrow_x,
                  (s8)offset + gDialog->arrow_y, 0,
                  0, 0, 0, 0, gDialog->cursor_tile, 0, 0);
        gDialog->arrow_phase &= 0x1F;
    }
}
