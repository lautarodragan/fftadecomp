/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08016D64.c
 * Original SHA-256: a13b7195c1f2bcb489a7b2b0e4e7572857c42eb8b4a9a0d2c8a2839c2aee93ce
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08016D64 StartWindowClosing */
#include "windows/window.h"

void StartWindowClosing(Window *window)
{
    window->state &= ~WINDOW_OPEN;
    window->motion &= 0xFF & ~WINDOW_SLOWLY;
    if (window->motion == WINDOW_AT_ONCE) {
        window->drawn_width = window->drawn_height = 0;
        window->target_width = window->target_height = 0;
    } else {
        u32 steps;
        u16 flags;
        u32 bubble;
        u16 all_flags;
        u16 still_bubble;
        u8 width;
        u8 height;

        window->drawn_width = window->width;
        window->drawn_height = window->height;
        steps = 4;
        all_flags = window->flags;
        bubble = all_flags & WINDOW_BUBBLE;
        width = window->width;
        height = window->height;
        flags = all_flags;
        if (bubble)
            window->width_step = steps;
        else
            window->width_step = (u8)(width / steps);
        if (window->width_step == 0)
            window->width_step = 1;
        if (window->motion & WINDOW_GROW_BOTH_WAYS)
            window->width_step += window->width_step & 1;
        still_bubble = flags & WINDOW_BUBBLE;
        if (still_bubble || !(window->motion & WINDOW_GROW_BOTH_WAYS)) {
            window->height_step = 1;
            window->target_width = 0;
            window->target_height = height;
        } else {
            window->height_step = (u8)(height / steps);
            if (window->height_step == 0)
                window->height_step = 1;
            window->target_width = window->target_height = 0;
        }
    }
}
