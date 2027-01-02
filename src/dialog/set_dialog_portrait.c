/* 0x08013108 SetDialogPortrait */
#include "dialog/dialog.h"

extern const u8 *GetPortraitImage(u8 graphics) __asm__("GetIndexedGraphicsLayoutRecord");

/* vram: bytes from 0x06010000, where the tiles go. */
void SetDialogPortrait(u8 graphics, u8 palette, u8 right, u32 vram)
{
    gDialog->options &= 0xFFFF & ~DIALOG_UNIT_PORTRAIT;
    gDialog->portrait.packed = (graphics << 8) | palette;
    gDialog->portrait_vram = vram;
    gDialog->portrait_image = GetPortraitImage(graphics);
    if (right) {
        gDialog->portrait_side &= 0xFF & ~DIALOG_PORTRAIT_LEFT;
        gDialog->portrait_side |= DIALOG_PORTRAIT_RIGHT;
        gDialog->window_flags |= WINDOW_BUBBLE_LEFT;
        gDialog->motion |= WINDOW_GROW_LEFT;
    } else {
        gDialog->portrait_side &= 0xFF & ~DIALOG_PORTRAIT_RIGHT;
        gDialog->portrait_side |= DIALOG_PORTRAIT_LEFT;
        gDialog->window_flags &= 0xFFFF & ~WINDOW_BUBBLE_LEFT;
        gDialog->motion &= 0xFF & ~WINDOW_GROW_LEFT;
    }
}
