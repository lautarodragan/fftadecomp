/* 0x08011C60 DrawDialogPortrait */
#include "dialog/dialog.h"

extern void DrawSprite(const void *image, s32 x, s32 y, s32 object_mode, s32 mosaic,
                      s32 color_mode, s32 flip_x, s32 flip_y, s32 tile, s32 priority,
                      s32 palette);

void DrawDialogPortrait(void)
{
    Dialog *dialog = gDialog;

    if (dialog != 0 && dialog->state > 1 && (dialog->options & DIALOG_PORTRAIT_VISIBLE)) {
        const u8 *image = dialog->portrait_image;

        if (image != 0)
            DrawSprite(image, (s16)dialog->portrait_x, (s16)dialog->portrait_y, 0, 0, 1,
                      1u & ~(dialog->window_flags >> 4), 0, dialog->portrait_vram >> 5, 0, 0);
    }
}
