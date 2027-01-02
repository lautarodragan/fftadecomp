/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08011860.c
 * Original SHA-256: cb74cf962816c64a5d4fbdec4e775a21bfaba4a51ddc1b3e5b82dc85cf854795
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08011860 UpdateDialog */
#include "dialog/dialog.h"
#include "engine/keys.h"
#include "text/text_context.h"

extern void PlaySound(u32 number);
extern void WriteSaveByte(u16 index, u32 value) __asm__("func_080C95C0");
extern u8 IsVBlankJobDone(u8 slot);
extern void UpdateDialogText(void);
extern void DrawDialogMoreArrow(void);
extern void DrawDialogChoiceCursor(void);
extern void ShowPreviousDialogPage(void);

enum { KEYS_LEFT_RIGHT = KEY_LEFT | KEY_RIGHT, KEYS_UP_DOWN = KEY_UP | KEY_DOWN };
enum { SOUND_CONFIRM = 0x64, SOUND_CANCEL = 0x69, SOUND_MOVE = 0x6D };
enum { SAVE_BYTE_DIALOG_CHOICE = 0x13 };

/* 0: still open, 1: closed, 2: the text waits for ContinueDialog. */
u32 UpdateDialog(void)
{
    u16 keys;
    u16 pressed;

    if (gDialog == 0)
        return 1;

    switch (gDialog->state) {
    case DIALOG_LAY_OUT:
        LayOutDialog();
        if (gDialog->on_open)
            gDialog->on_open();
        if (gDialog->window_flags & WINDOW_INVISIBLE)
            gDialog->state = DIALOG_START_TEXT;
        else
            gDialog->state = DIALOG_OPEN_WINDOW;
        break;
    case DIALOG_CLOSED:
        gDialog->options &= 0xFFFF & ~DIALOG_PORTRAIT_VISIBLE;
        gDialog = 0;
        return 1;
    case DIALOG_WAIT_FOR_CALLER:
        if (gDialog->waiting_for_caller == 0) {
            gDialog->state = gDialog->next_state;
            break;
        }
        return 2;
    case DIALOG_OPEN_WINDOW:
        OpenDialogWindow();
        gDialog->state = DIALOG_WINDOW_OPENING;
        break;
    case DIALOG_WINDOW_OPENING:
        if (!IsVBlankJobDone(gDialog->callback_slot))
            break;
        if (gDialog->portrait_side)
            gDialog->options |= DIALOG_PORTRAIT_VISIBLE;
        gDialog->state = DIALOG_START_TEXT;
        break;
    case DIALOG_WINDOW_CLOSING:
        if (!(gDialog->window_flags & WINDOW_INVISIBLE) &&
            !IsVBlankJobDone(gDialog->callback_slot))
            break;
        if (gDialog->on_close)
            gDialog->on_close();
        gDialog->state = DIALOG_CLOSED;
        break;
    case DIALOG_START_TEXT:
        StartDialogText();
        gDialog->state = DIALOG_PRINT;
        break;
    case DIALOG_PRINT:
        UpdateDialogText();
        break;
    case DIALOG_WAIT_FOR_BUTTON:
        if (gDialog->timer) {
            gDialog->timer--;
            if (gDialog->timer)
                goto update;
        }
        pressed = gKeys.pressed;
        if ((keys = gDialog->confirm_keys & pressed)) {
            if (keys & KEY_SELECT)
                gTextContext.confirmed_with_select = 1;
            if (gDialog->page + 1 >= gDialog->page_count &&
                (keys & KEY_DIRECTIONS))
                goto update;
            if (gDialog->options & DIALOG_PAGE_SOUND)
                PlaySound(SOUND_CONFIRM);
            gDialog->state = gDialog->next_state;
        } else if ((keys = gDialog->back_keys & pressed)) {
            if (gDialog->page == 0 && (keys & KEY_DIRECTIONS))
                goto update;
            PlaySound(SOUND_CANCEL);
            gDialog->state = DIALOG_PAGE_BACK;
        }
    update:
        DrawDialogMoreArrow();
        break;
    case DIALOG_WAIT_FRAMES:
        if (gKeys.pressed & gDialog->confirm_keys)
            gDialog->timer = 0;
        if (gDialog->timer) {
            gDialog->timer--;
            break;
        }
        gDialog->state = gDialog->next_state;
        break;
    case DIALOG_CHOOSE:
        if (gDialog->timer) {
            gDialog->timer--;
            if (gDialog->timer)
                goto choose;
        }
        if (gKeys.pressed & KEY_A) {
            PlaySound(SOUND_CONFIRM);
            gDialog->state = gDialog->next_state;
            WriteSaveByte(SAVE_BYTE_DIALOG_CHOICE, gDialog->choice);
        } else if (gKeys.pressed & KEY_B) {
            PlaySound(SOUND_CANCEL);
            gDialog->choice = 0xFF;
            gDialog->state = gDialog->next_state;
            WriteSaveByte(SAVE_BYTE_DIALOG_CHOICE, gDialog->choice);
            break;
        } else if (gKeys.repeat & KEYS_LEFT_RIGHT) {
            if (!gDialog->choice_vertical) {
                PlaySound(SOUND_MOVE);
                gDialog->choice ^= 1;
            }
        } else if (gKeys.repeat & KEYS_UP_DOWN) {
            if (gDialog->choice_vertical) {
                PlaySound(SOUND_MOVE);
                gDialog->choice ^= 1;
            }
        }
    choose:
        DrawDialogChoiceCursor();
        break;
    case DIALOG_PAGE_BACK:
        ShowPreviousDialogPage();
        gDialog->state = DIALOG_PRINT;
        break;
    }
    return 0;
}
