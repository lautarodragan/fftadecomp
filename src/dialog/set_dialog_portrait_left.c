/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080131A4.c
 * Original SHA-256: 7b966ec985ee460f0a600020a77325e183c7ddfefdb12403537ffabbc219c43c
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
/* 0x080131A4 SetDialogPortraitLeft */
#include "dialog/dialog.h"

extern const u8 *GetPortraitImage(u8 graphics) __asm__("func_080CB968");

void SetDialogPortraitLeft(u8 graphics, u8 palette)
{
    u32 vram = 0x4800;

    gDialog->options &= 0xFFFF & ~DIALOG_UNIT_PORTRAIT;
    gDialog->portrait.packed = (graphics << 8) | palette;
    gDialog->portrait_vram = vram;
    gDialog->portrait_image = GetPortraitImage(graphics);
    gDialog->portrait_side &= 0xFF & ~DIALOG_PORTRAIT_RIGHT;
    gDialog->portrait_side |= DIALOG_PORTRAIT_LEFT;
    gDialog->window_flags &= 0xFFFF & ~WINDOW_BUBBLE_LEFT;
    gDialog->motion &= 0xFF & ~WINDOW_GROW_LEFT;
}
