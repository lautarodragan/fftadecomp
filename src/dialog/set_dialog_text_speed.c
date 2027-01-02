/* 0x080133B0 SetDialogTextSpeed */
#include "dialog/dialog.h"
#include "game/state.h"

#define IS_FAST(dialog) ((dialog)->speed == DIALOG_SPEED_FAST)

/* 0x100 is one glyph in each frame. */
void SetDialogTextSpeed(u16 speed)
{
    Dialog *dialog = gDialog;

    dialog->speed = speed ? speed : 1;
    if (gGame.settings.message_speed == MESSAGE_SPEED_FAST)
        dialog->speed = DIALOG_SPEED_FAST;
    dialog = gDialog;
    if (IS_FAST(dialog)) {
        dialog->time = DIALOG_TIME_MAX;
        dialog->silent = 1;
    }
}
