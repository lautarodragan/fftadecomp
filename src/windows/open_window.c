/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08016C90.c
 * Original SHA-256: ab395ebe87ecdee05f7832504a9d7a034a4651bf5b8449c5a3c96d1845103ed7
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08016C90 OpenWindow */
#include "windows/window.h"

extern void PlaySound(u32 number);

enum { SOUND_WINDOW = 0x65 };

/* Then pass UpdateWindow to StartVBlankJob. */
void OpenWindow(Window *window, u8 motion)
{
    u8 steps;

    if (!(window->state & WINDOW_SILENT))
        PlaySound(SOUND_WINDOW);
    window->state |= WINDOW_OPEN;

    if (motion == WINDOW_AT_ONCE) {
        window->drawn_width = window->width;
        window->drawn_height = window->height;
        window->motion = motion;
    } else {
        window->drawn_width = 0;
        window->drawn_height = 0;
        window->motion = motion & (0xFF & ~WINDOW_SLOWLY);
        steps = (motion & WINDOW_SLOWLY) ? 8 : 4;
        if (window->flags & WINDOW_BUBBLE)
            window->width_step = 4;
        else
            window->width_step = (u8)((u32)window->width / steps);
        if (!window->width_step)
            window->width_step = 1;
        if (window->motion & WINDOW_GROW_BOTH_WAYS)
            window->width_step += window->width_step & 1;
        if ((window->flags & WINDOW_BUBBLE) || !(window->motion & WINDOW_GROW_BOTH_WAYS)) {
            window->height_step = 1;
            window->drawn_height = window->height;
        } else {
            window->height_step = (u8)((u32)window->height / steps);
            if (!window->height_step)
                window->height_step = 1;
        }
    }
    window->target_width = window->width;
    window->target_height = window->height;
}
