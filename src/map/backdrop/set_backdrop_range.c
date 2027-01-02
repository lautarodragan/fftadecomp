/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801DD34.c
 * Original SHA-256: b0275140bf80b6d05302026d847964e2474d49212d8fbb53a99edd1bd5ac1c9a
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801DD34 SetBackdropRange */
#include "map/map.h"

/* ORIGINAL BUG: the last address is counted in bytes, not in colours. See
 * docs/original-bugs.md. */
void SetBackdropRange(u16 color_count, u16 top, u16 bottom, const u16 *colors)
{
    MapBackdrop *backdrop = &gMapBackdrop;

    if (backdrop->number != 0xFF) {
        backdrop->color_count = color_count;
        backdrop->top = top;
        backdrop->bottom = bottom;
        backdrop->first = colors;
        backdrop->last = (const u16 *)((u32)colors + backdrop->color_count - 160);
    }
}
