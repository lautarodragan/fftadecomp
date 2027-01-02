/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08012950.c
 * Original SHA-256: a135a0c9d14cd884a5fa8366d8a396b1e231d63e87e3a2b753df3cf40c0784e2
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08012950 PrintDialogText */
#include "dialog/dialog.h"
#include "game/state.h"

extern u8 ReturnFromTextVariable(void);
extern u8 UpdateDialogWindow(void);
extern u8 StartVBlankJob(u8 (*callback)(void), u32 argument);
extern void PlaySound(u32 number);

enum { SOUND_LETTER = 0x6E };

/* Each frame adds the speed to the time, and each glyph and most codes cost
 * DIALOG_GLYPH_TIME. */
u8 PrintDialogText(u8 at_once)
{
    s32 silent = 0;

    if (at_once) {
        gDialog->time = DIALOG_TIME_MAX;
        silent = 1;
    } else {
        if (gDialog->time + gDialog->speed <= DIALOG_TIME_MAX - 1)
            gDialog->time += gDialog->speed;
    }

    while (gDialog->time > DIALOG_GLYPH_TIME) {
        u8 code = *gDialog->cursor;

        if (code == 0) {
            if (!ReturnFromTextVariable()) {
                CloseWindow(&gDialog->window, gDialog->motion);
                if (gDialog->portrait_side)
                    gDialog->options &= 0xFFFF & ~DIALOG_PORTRAIT_VISIBLE;
                if (!(gDialog->window_flags & WINDOW_INVISIBLE))
                    gDialog->callback_slot = StartVBlankJob(UpdateDialogWindow, 0);
                gDialog->state = DIALOG_WINDOW_CLOSING;
                break;
            }
        } else if (code & TEXT_GLYPH_FLAG) {
            DrawGlyph(&gDialog->pen, (u16)(((code << 8) | gDialog->cursor[1]) & 0x7FFF));
            gDialog->cursor += 2;
            if (!gDialog->silent && !silent) {
                PlaySound(SOUND_LETTER);
                if (gGame.settings.message_speed == MESSAGE_SPEED_FAST)
                    gDialog->silent = 1;
            }
        } else if (code == TEXT_CODE) {
            if (RunTextControl())
                break;
        }
        gDialog->time -= DIALOG_GLYPH_TIME;
    }
    return gDialog->state;
}
