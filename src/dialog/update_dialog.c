/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08011860.c
 * Original SHA-256: cb74cf962816c64a5d4fbdec4e775a21bfaba4a51ddc1b3e5b82dc85cf854795
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

// 0x08011860: complete [0x08011860, 0x08011B30), 720 bytes, 291 instructions.
// Steps the window object through its open, wait, input and close phases.

typedef struct {
    u8 unknown_00[8];
    u8 state;
    u8 next_state;
    u8 unknown_0a[2];
    u16 flags;
    u8 unknown_0e[0x0d];
    u8 timer;
    u8 unknown_1c[4];
    u16 confirm_keys;
    u16 cancel_keys;
    u8 unknown_24[2];
    u8 busy;
    u8 message;
    u8 unknown_28;
    u8 count;
    u8 cursor;
    u8 mark_closed;
    u8 unknown_2c[0x0e];
    u16 options;
    u8 unknown_3c[5];
    u8 choice;
    u8 locked;
    u8 unknown_43[0x709];
    void (*on_open)(void);
    void (*on_close)(void);
} Window08011860;

typedef struct {
    u16 held;
    u16 pressed;
    u16 repeated;
} Input08011860;

typedef struct {
    u8 unknown_00[0xb6];
    u8 confirm_sound;
} Sound08011860;

extern Window08011860 *gDialog;
extern Input08011860 data_03000000;
extern Sound08011860 gTextContext;
extern void LayOutDialog(void);
extern void OpenDialogWindow(void);
extern u8 func_080099A4(u8 message);
extern void StartDialogText(void);
extern void UpdateDialogText(void);
extern void ShowPreviousDialogPage(void);
extern void DrawDialogMoreArrow(void);
extern void DrawDialogChoiceCursor(void);
extern void func_08141540(u32 sound);
extern void func_080C95C0(u16 index, u32 value);

u32 UpdateDialog(void)
{
    u16 keys;
    u16 pressed;

    if (gDialog == 0)
        return 1;
    switch (gDialog->state) {
    case 0:
        LayOutDialog();
        if (gDialog->on_open)
            gDialog->on_open();
        if (gDialog->flags & 0x1000)
            gDialog->state = 4;
        else
            gDialog->state = 1;
        break;
    case 11:
        gDialog->options &= 0xfeff;
        gDialog = 0;
        return 1;
    case 8:
        if (gDialog->busy == 0) {
            gDialog->state = gDialog->next_state;
            break;
        }
        return 2;
    case 1:
        OpenDialogWindow();
        gDialog->state = 2;
        break;
    case 2:
        if (!func_080099A4(gDialog->message))
            break;
        if (gDialog->mark_closed)
            gDialog->options |= 0x100;
        gDialog->state = 4;
        break;
    case 3:
        if (!(gDialog->flags & 0x1000) &&
            !func_080099A4(gDialog->message))
            break;
        if (gDialog->on_close)
            gDialog->on_close();
        gDialog->state = 11;
        break;
    case 4:
        StartDialogText();
        gDialog->state = 5;
        break;
    case 5:
        UpdateDialogText();
        break;
    case 6:
        if (gDialog->timer) {
            gDialog->timer--;
            if (gDialog->timer)
                goto update;
        }
        pressed = data_03000000.pressed;
        if ((keys = gDialog->confirm_keys & pressed)) {
            if (keys & 4)
                gTextContext.confirm_sound = 1;
            if (gDialog->cursor + 1 >= gDialog->count &&
                (keys & 0xf0))
                goto update;
            if (gDialog->options & 0x40)
                func_08141540(0x64);
            gDialog->state = gDialog->next_state;
        } else if ((keys = gDialog->cancel_keys & pressed)) {
            if (gDialog->cursor == 0 && (keys & 0xf0))
                goto update;
            func_08141540(0x69);
            gDialog->state = 10;
        }
    update:
        DrawDialogMoreArrow();
        break;
    case 7:
        if (data_03000000.pressed & gDialog->confirm_keys)
            gDialog->timer = 0;
        if (gDialog->timer) {
            gDialog->timer--;
            break;
        }
        gDialog->state = gDialog->next_state;
        break;
    case 9:
        if (gDialog->timer) {
            gDialog->timer--;
            if (gDialog->timer)
                goto choose;
        }
        if (data_03000000.pressed & 1) {
            func_08141540(0x64);
            gDialog->state = gDialog->next_state;
            func_080C95C0(0x13, gDialog->choice);
        } else if (data_03000000.pressed & 2) {
            func_08141540(0x69);
            gDialog->choice = 0xff;
            gDialog->state = gDialog->next_state;
            func_080C95C0(0x13, gDialog->choice);
            break;
        } else if (data_03000000.repeated & 0x30) {
            if (!gDialog->locked) {
                func_08141540(0x6d);
                gDialog->choice ^= 1;
            }
        } else if (data_03000000.repeated & 0xc0) {
            if (gDialog->locked) {
                func_08141540(0x6d);
                gDialog->choice ^= 1;
            }
        }
    choose:
        DrawDialogChoiceCursor();
        break;
    case 10:
        ShowPreviousDialogPage();
        gDialog->state = 5;
        break;
    }
    return 0;
}
