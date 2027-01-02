/* 0x08012BEC UpdateDialogText */
#include "dialog/dialog.h"
#include "engine/keys.h"

void UpdateDialogText(void)
{
    u32 at_once = 0;
    u32 state;

    /* Until the state changes, or the time of this frame is used up. */
    while (state = gDialog->state, PrintDialogText(at_once) == state) {
        if (gKeys.pressed & (KEY_A | KEY_B))
            at_once = 1;
        if (gDialog->automatic == 1 || at_once == 0)
            return;
    }
}
