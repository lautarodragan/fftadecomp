/* 0x0802E08C SetLawRowIcon */
#include "laws/functions.h"
#include "laws/law_window.h"

extern const u8 gCursorImage[] __asm__("StyleEnabledAsset");
extern const u8 gCrossImage[] __asm__("StyleDisabledAsset");

/* The arrow left of a law in force, or the cross while a card would remove it. */
void SetLawRowIcon(u32 row, u32 in_force)
{
    u32 show_arrow = in_force << 24;
    LawRowIcon *icon = &gLawWindow->row_icons[row];
    LawWindow *window;

    if (show_arrow)
        icon->image = gCursorImage;
    else
        icon->image = gCrossImage;
    window = gLawWindow;
    icon->x = (window->x - 1) * 8 + 2;
    icon->y = ((row + 1) * 2 + window->y) * 8;
}
