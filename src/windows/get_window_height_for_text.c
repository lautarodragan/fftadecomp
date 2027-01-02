/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08013ACC.c
 * Original SHA-256: b639706461f70fbce6b38f213ba63e8814af5304fb31b87d887767ba57c9a657
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08013ACC GetWindowHeightForText */
#include "windows/window.h"

u8 GetWindowHeightForText(u8 lines, u16 flags)
{
    u16 low_border = flags & (WINDOW_INVISIBLE | WINDOW_NOTICE | WINDOW_CAPTION | WINDOW_BUBBLE);

    if (flags & WINDOW_NO_ROW_MARGINS)
        return lines * 2;
    if (!low_border)
        return lines * 2 + 3;
    return lines * 2 + 2;
}
