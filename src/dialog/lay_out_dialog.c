/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08011D9C.c
 * Original SHA-256: 0059286e63f19a8d9fef7b62074bc6c89ed94652a85161425e751e794818d79e
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08011D9C LayOutDialog */
#include "dialog/dialog.h"

extern void RunLeadingTextControls(void);

enum { SCREEN_WIDTH_TILES = 30, SCREEN_HEIGHT_TILES = 20, BUBBLE_WIDTH_MAX = 27 };

void LayOutDialog(void)
{
    u8 width;
    u8 height;

    RunLeadingTextControls();

    gDialog->width = gDialog->text_width;
    if (gDialog->window_flags & WINDOW_BUBBLE_LEFT)
        gDialog->width += 2;
    if (gDialog->portrait_side) {
        gDialog->width += (gDialog->window_flags & WINDOW_BUBBLE_LEFT) ? 6 : 8;
        if (gDialog->width > BUBBLE_WIDTH_MAX)
            gDialog->width = BUBBLE_WIDTH_MAX;
    }

    width = GetWindowWidthForText(gDialog->width, gDialog->window_flags);
    height = GetWindowHeightForText(gDialog->height >> 1, gDialog->window_flags);
    switch (gDialog->x) {
    case DIALOG_CENTERED:
        gDialog->x = (SCREEN_WIDTH_TILES - width) >> 1;
        break;
    case DIALOG_AT_END:
        gDialog->x = SCREEN_WIDTH_TILES - width;
        break;
    }
    switch (gDialog->y) {
    case DIALOG_CENTERED:
        gDialog->y = (SCREEN_HEIGHT_TILES - height) >> 1;
        break;
    case DIALOG_AT_END:
        gDialog->y = SCREEN_HEIGHT_TILES - height;
        break;
    }

    if (gDialog->portrait_side) {
        if (gDialog->portrait_side & DIALOG_PORTRAIT_LEFT)
            gDialog->portrait_x = 0;
        else
            gDialog->portrait_x = 240;
        gDialog->portrait_y = (gDialog->y << 3) + 56;
    }
    gDialog->options &= 0xFFFF & ~DIALOG_PORTRAIT_VISIBLE;
}
