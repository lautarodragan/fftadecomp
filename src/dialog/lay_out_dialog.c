/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08011D9C.c
 * Original SHA-256: 0059286e63f19a8d9fef7b62074bc6c89ed94652a85161425e751e794818d79e
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

struct Layout08011D9C {
    u8 unknown_00[0x0c];
    u16 flags;
    s8 column;
    s8 row;
    u8 width;
    u8 height;
    u8 unknown_12[8];
    u8 base_width;
    u8 unknown_1b[0x10];
    u8 column_flags;
    u8 unknown_2c[0x0e];
    u16 options;
    u16 window_x;
    u16 window_y;
};

extern struct Layout08011D9C *gDialog;
extern void RunLeadingTextControls(void);
extern u8 GetWindowWidthForText(u8 width, u16 flags);
extern u8 GetWindowHeightForText(u8 height, u16 flags);

/* Target: [0x08011D9C, 0x08011EA4), 264 bytes, 119 instructions. */
void LayOutDialog(void)
{
    u8 width;
    u8 height;

    RunLeadingTextControls();
    gDialog->width = gDialog->base_width;
    if (gDialog->flags & 0x10)
        gDialog->width += 2;
    if (gDialog->column_flags) {
        gDialog->width += (gDialog->flags & 0x10) ? 6 : 8;
        if (gDialog->width > 27)
            gDialog->width = 27;
    }
    width = GetWindowWidthForText(gDialog->width, gDialog->flags);
    height = GetWindowHeightForText(gDialog->height >> 1, gDialog->flags);
    switch (gDialog->column) {
    case -1:
        gDialog->column = (30 - width) >> 1;
        break;
    case -2:
        gDialog->column = 30 - width;
        break;
    }
    switch (gDialog->row) {
    case -1:
        gDialog->row = (20 - height) >> 1;
        break;
    case -2:
        gDialog->row = 20 - height;
        break;
    }
    if (gDialog->column_flags) {
        if (gDialog->column_flags & 1)
            gDialog->window_x = 0;
        else
            gDialog->window_x = 0xf0;
        gDialog->window_y = (gDialog->row << 3) + 0x38;
    }
    gDialog->options &= 0xfeff;
}
