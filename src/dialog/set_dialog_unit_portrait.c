/* 0x080132B8 SetDialogUnitPortrait */
#include "dialog/dialog.h"

extern const u8 *GetUnitPortraitImage(const void *unit) __asm__("RetailCall_080CB928");

/* unit 0: no portrait. */
void SetDialogUnitPortrait(const void *unit, u8 right)
{
    u32 vram = 0x4800;

    gDialog->options |= DIALOG_UNIT_PORTRAIT;
    gDialog->portrait.unit = (void *)unit;
    gDialog->portrait_vram = vram;
    if (unit)
        gDialog->portrait_image = GetUnitPortraitImage(unit);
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
    if (!unit)
        gDialog->portrait_side = 0;
}
