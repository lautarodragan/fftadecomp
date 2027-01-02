/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08016BBC.c
 * Original SHA-256: 6043a365d09d946138ed782e25deda5d6750007f00fbb6be4acf195c77e21032
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08016BBC GetWindowBackgroundSize */
#include "windows/window.h"

/* Bytes that SaveWindowBackground fills, without WINDOW_SAVED_FULL_ROWS. */
u16 GetWindowBackgroundSize(const Window *window)
{
    u16 size = window->width * window->height * 2;

    if (window->inner_tilemap != 0)
        size *= 2;
    return size;
}
